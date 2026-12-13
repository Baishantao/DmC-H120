from pathlib import Path
import re,os,subprocess as sp,sys,shutil,difflib
w=Path(__file__).resolve().parent
r=w
(w/'Q60').mkdir(exist_ok=True)
src=w/'port'
b=src/'out/gpu'
bin=Path(sys.argv[1]).resolve()/'clang64/bin'
os.environ['PATH']=str(bin)+os.pathsep+os.environ['PATH']
v='gpu/shadps4/video_core/renderer_vulkan/'
d=w/'s3src'
cmds=sp.check_output(['ninja','-C',b,'-t','commands','sacredfire'],text=True).splitlines()
ninja=(b/'build.ninja').read_text().splitlines()
i=next(i for i,l in enumerate(ninja) if l.startswith('build sacredfire.exe:'))
objs=ninja[i].split(' ',3)[3].split(' |')[0]
libs=ninja[i+4].split(' = ',1)[1]
assert libs.startswith('libbbgpu.a') and objs.endswith('.obj')
header='video_core/renderer_vulkan/vk_rasterizer.h'
path='gpu/shadps4/'+header
patch=''.join(difflib.unified_diff((src/path).read_text().splitlines(True),(w/'q60src'/header).read_text().splitlines(True),'a/'+path,'b/'+path))
header='video_core/renderer_vulkan/vk_scene_resolution.h'
path='gpu/shadps4/'+header
patch+=''.join(difflib.unified_diff((src/path).read_text().splitlines(True),(w/'q60src'/header).read_text().splitlines(True),'a/'+path,'b/'+path))
extra=[]
jobs=[]
for name in ['vk_pipeline_cache.cpp','vk_pipeline_serialization.cpp','vk_rasterizer.cpp','vk_scene_resolution.cpp','vk_presenter.cpp','vk_instance.cpp','vk_swapchain.cpp','vk_platform.cpp','driver.cpp','window.cpp','bbport_overlay.cpp']:
 if name=='driver.cpp': v='gpu/shadps4/core/libraries/videoout/'
 if name=='window.cpp': v='gpu/shim/'
 old=(src/v/name).read_text(encoding='utf8')
 unit=w/'q60src' if (w/'q60src'/name).exists() else d
 new=(unit/name).read_text(encoding='utf8')
 patch+=''.join(difflib.unified_diff(old.splitlines(True),new.splitlines(True),'a/'+v+name,'b/'+v+name))
 obj=unit/(name+'.obj')
 if not obj.exists() or obj.stat().st_mtime<(unit/name).stat().st_mtime:
  cmd=next(l for l in cmds if l.endswith('/'+v+name) and ' -c ' in l).split(' -MD ')[0]
  cmd=cmd.replace(' -I',' -I"'+str(w/'q60src')+'" -I',1)
  if len(jobs)>=2 and jobs.pop(0).wait():sys.exit(1)
  cmd+=f' "-ffile-prefix-map={w}=Q60" "-ffile-prefix-map={w.as_posix()}=Q60"'
  jobs.append(sp.Popen(cmd+f' -I"{src/v}" -o "{obj}" -c "{unit/name}"',cwd=b))
 extra.append(obj.as_posix())
if any([p.wait() for p in jobs]):sys.exit(1)
(w/'Q60.patch').write_text(patch,encoding='utf8')
rsp=w/'q60src/qhd.rsp'
resource=w/'Q60/launcher.res.obj'
sp.run(['windres','-O','coff','q60.rc',str(resource)],cwd=w,check=True)
objs,count=re.subn(r'\S*sacredfire\.rc\.obj',resource.as_posix(),objs)
assert count==1
rsp.write_text(objs+' '+' '.join(extra)+' '+libs)
sp.run(['clang++','-O2','-DNDEBUG',*ninja[i+3].split(' = ')[1].split(),'@'+str(rsp),'-o',str(w/'Q60/sacredfire.exe')],cwd=b,check=True)

