// SPDX-FileCopyrightText: Copyright 2024-2026 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include <algorithm>
#include <limits>
#include "common/assert.h"
#include "common/logging/log.h"
#include "core/emulator_settings.h"
#include "imgui/renderer/imgui_core.h"
#include "sdl_window.h"
#include "video_core/renderer_vulkan/vk_instance.h"
#include "video_core/renderer_vulkan/vk_swapchain.h"

#include <chrono>
#include <atomic>
std::atomic_bool dmcSync60{false};
std::atomic_bool dmcAdjust{false};
namespace Vulkan {
extern bool p1Enabled;
namespace {
struct P1Timing {
    FILE* presents{};
    FILE* timing{};
    PFN_vkGetPastPresentationTimingEXT past{};
    VkPresentStageFlagsEXT stages{};
    uint64_t domain{},seq{};
    bool active{};
    uint32_t pending{};
    uint64_t lastOut{}, lastMiss{}, settle{}, lastID{}, lastDomain{};
    void phase(uint64_t id,uint64_t stamp, uint64_t clock){
        if (!dmcSync60.load() || !stamp) return;
        if (lastOut && stamp>lastOut && clock==lastDomain && id>settle){
            const uint64_t dt=stamp-lastOut;
            // A repeated refresh AND a discarded present close together:
            // shift the next software deadline once, then let the queues settle.
            if(dt>29000000 && dt<38000000 && id==lastID+2){
                if(lastMiss && id-lastMiss<=32){
                    dmcAdjust.store(true);
                    settle=id+90; lastMiss=0;
                    std::printf("Q60 phase correction at present %llu\n",(unsigned long long)id);
                } else lastMiss=id;
            }
        }
        lastOut=stamp; lastID=id; lastDomain=clock;
    }
    void configure(const Instance& instance,vk::SurfaceKHR surface,vk::SwapchainCreateInfoKHR& ci){
        active=false; pending=0; stages=0; lastOut=lastMiss=lastID=settle=0; dmcAdjust=false;
        const char* dir=std::getenv("DMC_P1_DIR");
        if(!dir)return;
        if(!presents){
            presents=std::fopen((std::string(dir)+"/present.csv").c_str(),"w");
            if(presents)std::fputs("id,unix_us,queue_us,code,mode\n",presents);
        }
        if(!p1Enabled)return;
        auto capsFn=VULKAN_HPP_DEFAULT_DISPATCHER.vkGetPhysicalDeviceSurfaceCapabilities2KHR;
        if(!capsFn)return;
        VkSurfaceCapabilitiesPresentId2KHR pid{VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_ID_2_KHR};
        VkPresentTimingSurfaceCapabilitiesEXT tc{VK_STRUCTURE_TYPE_PRESENT_TIMING_SURFACE_CAPABILITIES_EXT,&pid};
        VkSurfaceCapabilities2KHR caps{VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR,&tc};
        VkPhysicalDeviceSurfaceInfo2KHR si{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR,nullptr,surface};
        if(capsFn(instance.GetPhysicalDevice(),&si,&caps)!=VK_SUCCESS ||
           !pid.presentId2Supported || !tc.presentTimingSupported)return;
        stages=tc.presentStageQueries & (VK_PRESENT_STAGE_QUEUE_OPERATIONS_END_BIT_EXT |
                                      VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_OUT_BIT_EXT);
        if(stages)ci.flags=vk::SwapchainCreateFlagsKHR(VK_SWAPCHAIN_CREATE_PRESENT_TIMING_BIT_EXT |
                                                VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR);
    }
    void init(VkDevice dev,VkSwapchainKHR sc){
        if(!stages)return;
        auto& api=VULKAN_HPP_DEFAULT_DISPATCHER;
        auto setSize=api.vkSetSwapchainPresentTimingQueueSizeEXT;
        auto domains=api.vkGetSwapchainTimeDomainPropertiesEXT;
        past=api.vkGetPastPresentationTimingEXT;
        if(!past || !domains || !setSize || setSize(dev,sc,128)!=VK_SUCCESS)return;
        VkTimeDomainKHR types[16]{}; uint64_t ids[16]{},generation{};
        VkSwapchainTimeDomainPropertiesEXT info{VK_STRUCTURE_TYPE_SWAPCHAIN_TIME_DOMAIN_PROPERTIES_EXT,nullptr,16,types,ids};
        auto code=domains(dev,sc,&info,&generation);
        if(code!=VK_SUCCESS || !info.timeDomainCount)return;
        domain=ids[0];
        for(u32 i=0;i<info.timeDomainCount;i++)if(types[i]==VK_TIME_DOMAIN_QUERY_PERFORMANCE_COUNTER_KHR)domain=ids[i];
        if(!timing){
            timing=std::fopen((std::string(std::getenv("DMC_P1_DIR"))+"/display.csv").c_str(),"w");
            if(timing)std::fputs("id,domain,clock,queue_end,pixel_out,complete\n",timing);
        }
        active=timing!=nullptr;
        std::printf("Q60 timing active=%d stages=%x domain=%llu\n",int(active),stages,domain);
    }
    void collect(VkDevice dev,VkSwapchainKHR sc){
        if(!active || !pending)return;
        VkPastPresentationTimingInfoEXT in{VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_INFO_EXT,nullptr,0,sc};
        VkPastPresentationTimingEXT records[24]{};
        VkPresentStageTimeEXT times[24][2]{};
        for(u32 i=0;i<24;i++){
            records[i].sType=VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_EXT;
            records[i].presentStageCount=2; records[i].pPresentStages=times[i];
        }
        VkPastPresentationTimingPropertiesEXT out{VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_PROPERTIES_EXT,nullptr,0,0,24,records};
        auto code=past(dev,&in,&out);
        if(code!=VK_SUCCESS && code!=VK_INCOMPLETE){ active=false;return; }
        pending-=std::min(pending,out.presentationTimingCount);
        for(u32 i=0;i<out.presentationTimingCount;i++){
            auto& r=records[i];
            uint64_t end=0,px=0;
            for(u32 j=0;j<r.presentStageCount;j++){
                auto& t=times[i][j];
                if(t.stage==VK_PRESENT_STAGE_QUEUE_OPERATIONS_END_BIT_EXT)end=t.time;
                if(t.stage==VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_OUT_BIT_EXT)px=t.time;
            }
            if(r.reportComplete) phase(r.presentId,px,r.timeDomainId);
            std::fprintf(timing,"%llu,%u,%llu,%llu,%llu,%u\n",r.presentId,unsigned(r.timeDomain),r.timeDomainId,end,px,r.reportComplete);
        }
        if(seq%60==0)std::fflush(timing);
    }
};
static P1Timing p1;
}
}

namespace Vulkan {

static constexpr vk::SurfaceFormatKHR SURFACE_FORMAT_HDR = {
    .format = vk::Format::eA2B10G10R10UnormPack32,
    .colorSpace = vk::ColorSpaceKHR::eHdr10St2084EXT,
};

Swapchain::Swapchain(const Instance& instance_, const Frontend::WindowSDL& window_)
    : instance{instance_}, window{window_}, surface{CreateSurface(instance.GetInstance(), window)} {
    FindPresentFormat();
    FindPresentMode();

    Create(window.GetWidth(), window.GetHeight());
    ImGui::Core::Initialize(instance, window, image_count, surface_format.format);
}

Swapchain::~Swapchain() {
    Destroy();
    instance.GetInstance().destroySurfaceKHR(surface);
}

void Swapchain::Create(u32 width_, u32 height_) {
    width = width_;
    height = height_;
    needs_recreation = false;

    // bbport: a minimised window has a 0x0 surface (issue #31); no swapchain can have that extent.
    // The old one stays (presents are skipped) until the window is back.
    SetSurfaceProperties();
    if (extent.width == 0 || extent.height == 0) {
        zero_extent = true;
        needs_recreation = true;
        return;
    }
    zero_extent = false;

    // bbport: the old swapchain is retired through oldSwapchain instead of destroyed first.
    // NVIDIA's Wayland WSI keeps a wp_tearing_control per swapchain; a fresh swapchain on the
    // same surface was rejected ("Surface already has a tearing controller", SurfaceLost).
    const vk::SwapchainKHR old_swapchain = swapchain;
    swapchain = nullptr;
    Destroy();

    const std::array queue_family_indices = {
        instance.GetGraphicsQueueFamilyIndex(),
        instance.GetPresentQueueFamilyIndex(),
    };

    const bool exclusive = queue_family_indices[0] == queue_family_indices[1];
    const u32 queue_family_indices_count = exclusive ? 1u : 2u;
    const vk::SharingMode sharing_mode =
        exclusive ? vk::SharingMode::eExclusive : vk::SharingMode::eConcurrent;
    const auto format = needs_hdr ? SURFACE_FORMAT_HDR : surface_format;
    vk::SwapchainCreateInfoKHR swapchain_info = {
        .surface = surface,
        .minImageCount = image_count,
        .imageFormat = format.format,
        .imageColorSpace = format.colorSpace,
        .imageExtent = extent,
        .imageArrayLayers = 1,
        .imageUsage = vk::ImageUsageFlagBits::eColorAttachment |
                      vk::ImageUsageFlagBits::eTransferSrc | vk::ImageUsageFlagBits::eTransferDst,
        .imageSharingMode = sharing_mode,
        .queueFamilyIndexCount = queue_family_indices_count,
        .pQueueFamilyIndices = queue_family_indices.data(),
        .preTransform = transform,
        .compositeAlpha = composite_alpha,
        .presentMode = present_mode,
        .clipped = true,
        .oldSwapchain = old_swapchain,
    };

    p1.configure(instance,surface,swapchain_info);
    auto [swapchain_result, chain] = instance.GetDevice().createSwapchainKHR(swapchain_info);
    if(swapchain_result!=vk::Result::eSuccess && p1.stages){
        swapchain_info.flags={};p1.stages=0;
        auto retry=instance.GetDevice().createSwapchainKHR(swapchain_info);swapchain_result=retry.result;chain=retry.value;
    }
    ASSERT_MSG(swapchain_result == vk::Result::eSuccess, "Failed to create swapchain: {}",
               vk::to_string(swapchain_result));
    swapchain = chain;
    p1.init(instance.GetDevice(),swapchain);
    if (old_swapchain) {
        instance.GetDevice().destroySwapchainKHR(old_swapchain);
    }

    SetupImages();
    RefreshSemaphores();
}

void Swapchain::Recreate(u32 width_, u32 height_) {
    LOG_DEBUG(Render_Vulkan, "Recreate the swapchain: width={} height={} HDR={}", width_, height_,
              needs_hdr);
    Create(width_, height_);
}

void Swapchain::SetHDR(bool hdr) {
    if (needs_hdr == hdr) {
        return;
    }

    auto result = instance.GetDevice().waitIdle();
    if (result != vk::Result::eSuccess) {
        LOG_WARNING(ImGui, "Failed to wait for Vulkan device idle on mode change: {}",
                    vk::to_string(result));
    }

    needs_hdr = hdr;
    Recreate(width, height);
    ImGui::Core::OnSurfaceFormatChange(needs_hdr ? SURFACE_FORMAT_HDR.format
                                                 : surface_format.format);
}

bool Swapchain::AcquireNextImage() {
    vk::Device device = instance.GetDevice();
    vk::Result result =
        device.acquireNextImageKHR(swapchain, std::numeric_limits<u64>::max(),
                                   image_acquired[frame_index], VK_NULL_HANDLE, &image_index);

    switch (result) {
    case vk::Result::eSuccess:
        break;
    case vk::Result::eSuboptimalKHR:
    case vk::Result::eErrorSurfaceLostKHR:
    case vk::Result::eErrorOutOfDateKHR:
    case vk::Result::eErrorUnknown:
        needs_recreation = true;
        break;
    default:
        LOG_CRITICAL(Render_Vulkan, "Swapchain acquire returned unknown result {}",
                     vk::to_string(result));
        UNREACHABLE();
        break;
    }

    return !needs_recreation;
}

bool Swapchain::Present() {
    vk::PresentInfoKHR present_info = {
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &present_ready[image_index],
        .swapchainCount = 1,
        .pSwapchains = &swapchain,
        .pImageIndices = &image_index,
    };

    using namespace std::chrono;
    const uint64_t id=++p1.seq;
    p1.collect(instance.GetDevice(),swapchain);
    VkPresentTimingInfoEXT ti{VK_STRUCTURE_TYPE_PRESENT_TIMING_INFO_EXT,nullptr,0,0,p1.domain,p1.stages,0};
    VkPresentTimingsInfoEXT ts{VK_STRUCTURE_TYPE_PRESENT_TIMINGS_INFO_EXT,nullptr,1,&ti};
    VkPresentId2KHR ids{VK_STRUCTURE_TYPE_PRESENT_ID_2_KHR,&ts,1,&id};
    if(p1.active && p1.pending<112){ present_info.pNext=&ids; ++p1.pending; }
    const auto t0=steady_clock::now();
    auto result = instance.GetPresentQueue().presentKHR(present_info);
    if(p1.presents){
        const auto us=duration_cast<microseconds>(steady_clock::now()-t0).count();
        std::fprintf(p1.presents,"%llu,%lld,%lld,%d,%d\n",id,(long long)duration_cast<microseconds>(system_clock::now().time_since_epoch()).count(),(long long)us,int(result),int(present_mode));
        if(id%60==0)std::fflush(p1.presents);
    }
    if (result == vk::Result::eErrorOutOfDateKHR || result == vk::Result::eSuboptimalKHR) {
        needs_recreation = true;
    } else {
        ASSERT_MSG(result == vk::Result::eSuccess, "Swapchain presentation failed: {}",
                   vk::to_string(result));
    }

    frame_index = (frame_index + 1) % image_count;

    return !needs_recreation;
}

void Swapchain::FindPresentFormat() {
    const auto [formats_result, formats] =
        instance.GetPhysicalDevice().getSurfaceFormatsKHR(surface);
    ASSERT_MSG(formats_result == vk::Result::eSuccess, "Failed to query surface formats: {}",
               vk::to_string(formats_result));

    // Check if the device supports HDR formats. Here we care of Rec.2020 PQ only as it is expected
    // game output. Other variants as e.g. linear Rec.2020 will require additional color space
    // rotation
    supports_hdr =
        std::find_if(formats.begin(), formats.end(), [](const vk::SurfaceFormatKHR& format) {
            return format == SURFACE_FORMAT_HDR;
        }) != formats.end();
    // Also make sure that user allowed us to use HDR
    supports_hdr &= EmulatorSettings.IsHdrAllowed();

    // If there is a single undefined surface format, the device doesn't care, so we'll just use
    // RGBA sRGB.
    if (formats[0].format == vk::Format::eUndefined) {
        surface_format.format = vk::Format::eR8G8B8A8Unorm;
        surface_format.colorSpace = vk::ColorSpaceKHR::eSrgbNonlinear;
        return;
    }

    // Try to find a suitable format.
    for (const vk::SurfaceFormatKHR& sformat : formats) {
        vk::Format format = sformat.format;
        if (format != vk::Format::eR8G8B8A8Unorm && format != vk::Format::eB8G8R8A8Unorm) {
            continue;
        }

        surface_format.format = format;
        surface_format.colorSpace = sformat.colorSpace;
        return;
    }

    UNREACHABLE_MSG("Unable to find required swapchain format!");
}

void Swapchain::FindPresentMode() {
    const auto [modes_result, modes] =
        instance.GetPhysicalDevice().getSurfacePresentModesKHR(surface);
    if (modes_result != vk::Result::eSuccess) {
        LOG_ERROR(Render, "Failed to query available present modes, falling back to Fifo as "
                          "guaranteed supported option.");
        present_mode = vk::PresentModeKHR::eFifo;
        return;
    }

    const auto requested_mode = EmulatorSettings.GetPresentMode();
    if (requested_mode == "Mailbox") {
        present_mode = vk::PresentModeKHR::eMailbox;
    } else if (requested_mode == "Fifo") {
        present_mode = vk::PresentModeKHR::eFifo;
    } else if (requested_mode == "Immediate") {
        present_mode = vk::PresentModeKHR::eImmediate;
    } else {
        LOG_ERROR(Render_Vulkan, "Unknown present mode {}, defaulting to Mailbox.",
                  EmulatorSettings.GetPresentMode());
        present_mode = vk::PresentModeKHR::eMailbox;
    }

    if (std::ranges::find(modes, present_mode) == modes.cend()) {
        // FIFO is guaranteed to be supported by the Vulkan spec.
        constexpr auto fallback = vk::PresentModeKHR::eFifo;
        LOG_WARNING(Render, "Requested present mode {} is not supported, falling back to {}.",
                    vk::to_string(present_mode), vk::to_string(fallback));
        present_mode = fallback;
    }
}

void Swapchain::SetSurfaceProperties() {
    const auto [capabilities_result, capabilities] =
        instance.GetPhysicalDevice().getSurfaceCapabilitiesKHR(surface);
    ASSERT_MSG(capabilities_result == vk::Result::eSuccess,
               "Failed to query surface capabilities: {}", vk::to_string(capabilities_result));

    extent = capabilities.currentExtent;
    if (capabilities.currentExtent.width == std::numeric_limits<u32>::max()) {
        extent.width = std::max(capabilities.minImageExtent.width,
                                std::min(capabilities.maxImageExtent.width, width));
        extent.height = std::max(capabilities.minImageExtent.height,
                                 std::min(capabilities.maxImageExtent.height, height));
    }

    // Select number of images in swap chain, we prefer one buffer in the background to work on
    image_count = capabilities.minImageCount + 1;
    if (capabilities.maxImageCount > 0) {
        image_count = std::min(image_count, capabilities.maxImageCount);
    }

    // Prefer identity transform if possible
    transform = vk::SurfaceTransformFlagBitsKHR::eIdentity;
    if (!(capabilities.supportedTransforms & transform)) {
        transform = capabilities.currentTransform;
    }

    // Opaque is not supported everywhere.
    composite_alpha = vk::CompositeAlphaFlagBitsKHR::eOpaque;
    if (!(capabilities.supportedCompositeAlpha & vk::CompositeAlphaFlagBitsKHR::eOpaque)) {
        composite_alpha = vk::CompositeAlphaFlagBitsKHR::eInherit;
    }
}

void Swapchain::Destroy() {
    vk::Device device = instance.GetDevice();
    const auto wait_result = device.waitIdle();
    if (wait_result != vk::Result::eSuccess) {
        LOG_WARNING(Render_Vulkan, "Failed to wait for device to become idle: {}",
                    vk::to_string(wait_result));
    }

    for (auto& image_view : images_view) {
        device.destroyImageView(image_view);
    }
    images_view.clear();

    if (swapchain) {
        device.destroySwapchainKHR(swapchain);
    }

    for (const auto& sem : image_acquired) {
        device.destroySemaphore(sem);
    }
    for (const auto& sem : present_ready) {
        device.destroySemaphore(sem);
    }

    image_acquired.clear();
    present_ready.clear();
}

void Swapchain::RefreshSemaphores() {
    const vk::Device device = instance.GetDevice();
    image_acquired.resize(image_count);
    present_ready.resize(image_count);

    for (vk::Semaphore& semaphore : image_acquired) {
        auto [semaphore_result, sem] = device.createSemaphore({});
        ASSERT_MSG(semaphore_result == vk::Result::eSuccess,
                   "Failed to create image acquired semaphore: {}",
                   vk::to_string(semaphore_result));
        semaphore = sem;
    }
    for (vk::Semaphore& semaphore : present_ready) {
        auto [semaphore_result, sem] = device.createSemaphore({});
        ASSERT_MSG(semaphore_result == vk::Result::eSuccess,
                   "Failed to create present ready semaphore: {}", vk::to_string(semaphore_result));
        semaphore = sem;
    }

    for (u32 i = 0; i < image_count; ++i) {
        SetObjectName(device, image_acquired[i], "Swapchain Semaphore: image_acquired {}", i);
        SetObjectName(device, present_ready[i], "Swapchain Semaphore: present_ready {}", i);
    }
}

void Swapchain::SetupImages() {
    vk::Device device = instance.GetDevice();
    auto [images_result, imgs] = device.getSwapchainImagesKHR(swapchain);
    ASSERT_MSG(images_result == vk::Result::eSuccess, "Failed to create swapchain images: {}",
               vk::to_string(images_result));
    images = std::move(imgs);
    image_count = static_cast<u32>(images.size());
    images_view.resize(image_count);
    for (u32 i = 0; i < image_count; ++i) {
        if (images_view[i]) {
            device.destroyImageView(images_view[i]);
        }
        auto [im_view_result, im_view] = device.createImageView(vk::ImageViewCreateInfo{
            .image = images[i],
            .viewType = vk::ImageViewType::e2D,
            .format = needs_hdr ? SURFACE_FORMAT_HDR.format : surface_format.format,
            .subresourceRange =
                {
                    .aspectMask = vk::ImageAspectFlagBits::eColor,
                    .levelCount = 1,
                    .layerCount = 1,
                },
        });
        ASSERT_MSG(im_view_result == vk::Result::eSuccess, "Failed to create image view: {}",
                   vk::to_string(im_view_result));
        images_view[i] = im_view;
    }

    for (u32 i = 0; i < image_count; ++i) {
        SetObjectName(device, images[i], "Swapchain Image {}", i);
        SetObjectName(device, images_view[i], "Swapchain ImageView {}", i);
    }
}

} // namespace Vulkan
