// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <vector>
#include <cstdint>
namespace DmcQuality {
inline bool Mode(const char* name) {
    const char* v = std::getenv("DMC_QUALITY");
    return v && !std::strcmp(v,name);
}
// Transform only the opacity of the recognized three-channel compositor.
// The disk cache holds the original module. Both creation paths use a temporary copy.
inline void Apply(uint64_t hash, std::vector<uint32_t>& w) {
    if (hash != 0xfe854eb672c32cd9ULL || (!Mode("balanced") && !Mode("clear"))) return;
    using U=uint32_t;
    if (w.size()<5 || w[0]!=0x07230203u || w[3]>0x3ffff0u) return;
    U fp=0,one=0; size_t constant=0,alpha=0;
    std::vector<size_t> extracts,muls;
    for(size_t i=5;i<w.size();) {
        U n=w[i]>>16,op=w[i]&65535;
        if (!n || n>w.size()-i) return;
        if(op==22 && n==3 && w[i+2]==32) fp=w[i+1];
        if(op==43 && n==4 && w[i+1]==fp && w[i+3]==0x3f800000u) {one=w[i+2];constant=i+n;}
        if(op==81 && n==5 && w[i+1]==fp && w[i+4]==3) extracts.push_back(i);
        i+=n;
    }
    if(!fp || !one) return;
    for(auto e:extracts) {
        std::vector<size_t> uses;
        for(size_t i=e+5;i<w.size();i+=w[i]>>16)
            if(w[i]==((5u<<16)|133u) && w[i+1]==fp && w[i+3]==w[e+2]) uses.push_back(i+3);
        if(uses.size()==3) {
            if(alpha) return;
            alpha=e; muls=uses;
        }
    }
    if(!alpha || constant>=alpha) {std::puts("DmC quality: unexpected compositor, unchanged");return;}
    U weight=one;
    if(Mode("balanced")) {
        U half=w[3]++, sum=w[3]++; weight=w[3]++;
        for(auto j:muls) w[j]=weight;
        U a=w[alpha+2];
        w.insert(w.begin()+alpha+5,{(5u<<16)|129u,fp,sum,one,a,(5u<<16)|133u,fp,weight,sum,half});
        w.insert(w.begin()+constant,{(4u<<16)|43u,fp,half,0x3f000000u});
    } else for(auto j:muls) w[j]=one;
    std::printf("DmC quality: compositor %s\n",Mode("balanced")?"balanced":"clear");
}
}
