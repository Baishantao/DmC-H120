# SPDX-License-Identifier: GPL-2.0-or-later
"""Assemble the frozen launcher with the runtime and transitive MSYS2 DLLs."""
import os
from pathlib import Path
import shutil
import sys
import pefile

src=Path(__file__).resolve().parent
msys=Path(sys.argv[1]).resolve()
dest=Path(sys.argv[2]).resolve()
runtime=Path(sys.argv[3]).resolve()
sys.path.insert(0,str(src/'port/dmc'))
from make_dmc_portable import SYSTEM_DLLS
target=dest/'bin'
target.mkdir(parents=True,exist_ok=True)
licenses=dest/'licenses'
licenses.mkdir(exist_ok=True)
shutil.copy2(runtime,target/'sacredfire.exe')
shutil.copy2(src/'LICENSE',dest)
shutil.copy2(src/'README-0.2.0.txt',dest/'README.txt')
(target/'VERSION').write_text('0.2.0-H120\n')
queue=[target/'sacredfire.exe']
found=set()
while queue:
    with pefile.PE(str(queue.pop()),fast_load=True) as pe:
        pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
        for entry in pe.DIRECTORY_ENTRY_IMPORT:
            name=entry.dll.decode().lower()
            if name in found or name[:-4] in SYSTEM_DLLS or name.startswith(('api-ms-','ext-ms-')):
                continue
            assert Path(name).name==name
            file=msys/'clang64/bin'/name
            shutil.copy2(file,target/name)
            found.add(name)
            queue.append(file)
notes=['DmC H120 v0.2.0 | 2026-12-14 | GPL-2.0-or-later','',
       'Derived from quinaaa/DmC-PC d055b0fde7b625d2242e71bb0871ea11f388f4d7',
       'https://github.com/quinaaa/DmC-PC',
       'Includes work from GetLostIn/CTR-NitroFueled-PC, bbport, SacredFire,',
       'Supermedo/bloodborne_pc and shadPS4 (video core and public symbol names).',
       'See the accompanying source archive for modifications, notices and build scripts.',
       'No game files are distributed. This is an unofficial project.',
       'Launcher: CPython, Tcl/Tk and PyInstaller with its bootloader exception.',
       'See licenses/ for bundled notices and the source tree for component copyrights.',
       'Windows runtime components retain their respective Microsoft terms.',
       'MSYS2 CLANG64 libraries copied unchanged. Package pages link to source and build recipes.',
       'https://github.com/msys2/MINGW-packages','']
for db in sorted((msys/'var/lib/pacman/local').glob('mingw-w64-clang-x86_64-*')):
    files=(db/'files').read_text(encoding='utf8').splitlines()
    provided=sorted(f.split('/')[-1].lower() for f in files if f.lower().startswith('clang64/bin/') and f.split('/')[-1].lower() in found)
    if not provided:continue
    meta={x.splitlines()[0]:', '.join(x.splitlines()[1:]) for x in
          (db/'desc').read_text(encoding='utf8').strip().split('\n\n') if x}
    name=meta['%NAME%']
    notes.extend([name+' '+meta['%VERSION%'],meta.get('%LICENSE%',''),meta.get('%URL%',''),
                  'https://packages.msys2.org/packages/'+name,', '.join(provided),''])
    for f in files:
        if f.startswith('clang64/share/licenses/') and not f.endswith('/') and (msys/f).is_file():
            out=licenses/'MSYS2'/Path(f).relative_to('clang64/share/licenses')
            out.parent.mkdir(parents=True,exist_ok=True)
            shutil.copy2(msys/f,out)
    found.difference_update(provided)
assert not found,found
for path in (src/'port').rglob('*'):
    if path.is_file() and path.name.lower().startswith(('license','copying','notice','copyright')):
        out=licenses/path.relative_to(src)
        out.parent.mkdir(parents=True,exist_ok=True)
        shutil.copy2(path,out)
python=Path(sys.base_prefix)
shutil.copy2(python/'LICENSE.txt',licenses/'Python.txt')
for path in (python/'tcl').glob('*/license.terms'):
    shutil.copy2(path,licenses/(path.parent.name+'.txt'))
for path in (Path(sys.prefix)/'Lib/site-packages').glob('pyinstaller-*.dist-info/licenses'):
    shutil.copytree(path,licenses/'PyInstaller',dirs_exist_ok=True)
(dest/'THIRD-PARTY.txt').write_text('\n'.join(notes),encoding='utf8')
print('DLLs',len(list(target.glob('*.dll'))))
