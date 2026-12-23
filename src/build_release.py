import collections,json,struct,subprocess,pathlib
P=pathlib.Path
def run(s):subprocess.run(s.split(),check=True)
keys=json.load(open('keys.json'))
assert len(set(k[0] for k in keys))==83
with open('layout.h','w') as f:
 for i,l,x,y,w in sorted(keys):
  l={66:"'",103:'Back',118:'PgUp',121:'PgDn',91:'Ctrl',98:'Ctrl',116:'Ins',94:'seu884L'}.get(i,l)
  print('{%d,%d,%d,%d,L%s},'%(i,x,y,w,json.dumps(l,ensure_ascii=False)),file=f)
import makelang
apis={
'comdlg32':'GetOpenFileNameW',
'winmm':'timeGetTime timeBeginPeriod timeEndPeriod',
'kernel32':'CreateDirectoryW CopyFileW GetFileAttributesW ReadFile WriteFile GetFileSizeEx GetLastError CreateEventW CancelIoEx GetOverlappedResult WaitForSingleObject GetUserDefaultUILanguage ExitProcess GetModuleHandleW GetTickCount64 Sleep GetCommandLineW GetModuleFileNameW CreateThread CloseHandle CreateFileW',
'ole32':'CoInitializeEx CoUninitialize CoCreateInstance',
'user32':'SetProcessDPIAware GetWindowRect SetWindowPos GetRawInputData RegisterRawInputDevices CreatePopupMenu AppendMenuW TrackPopupMenu DestroyMenu GetCursorPos GetDC ReleaseDC LoadIconW DrawIconEx GetClientRect IsZoomed SetForegroundWindow DestroyWindow PostMessageW SendMessageW FindWindowW RegisterWindowMessageW SystemParametersInfoW RegisterClassW CreateWindowExW ShowWindow GetMessageW TranslateMessage DispatchMessageW DefWindowProcW PostQuitMessage BeginPaint EndPaint InvalidateRect SetTimer DrawTextW LoadCursorW GetSystemMetrics MessageBoxW SetCapture ReleaseCapture',
'gdi32':'SetMapMode SetWindowExtEx SetViewportExtEx CreateDIBSection GdiFlush SetBrushOrgEx SetStretchBltMode StretchBlt StretchDIBits CreateCompatibleDC CreateCompatibleBitmap SelectObject DeleteObject DeleteDC BitBlt SetBkMode SetTextColor CreateSolidBrush GetStockObject RoundRect CreateFontW',
'advapi32':'RegGetValueW RegSetKeyValueW RegDeleteKeyValueW',
'shell32':'SHGetFolderPathW Shell_NotifyIconW',
'setupapi':'SetupDiGetClassDevsW SetupDiEnumDeviceInterfaces SetupDiGetDeviceInterfaceDetailW SetupDiDestroyDeviceInfoList',
'hid':'HidD_GetHidGuid HidD_GetPreparsedData HidP_GetCaps HidD_FreePreparsedData HidD_SetFeature HidD_GetFeature',
'msvcrt':'sin exp'}
# GCC Windows ABI -> LLVM's COFF assembler -> GNU PE linker.
import ctypes as c
L=c.CDLL('libLLVM-19.so')
V=c.c_void_p
S=c.c_char_p
I=c.c_int
def call(name,rt,args=(),*values):
 fn=getattr(L,'LLVM'+name)
 fn.restype=rt
 fn.argtypes=args
 return fn(*values)
for k in ['TargetInfo','Target','TargetMC','AsmParser','AsmPrinter']:
 call('InitializeX86'+k,None)
triple=b'x86_64-w64-windows-gnu'
target=V()
err=S()
assert not call('GetTargetFromTriple',I,[S,V,V],triple,c.byref(target),c.byref(err))
tm=call('CreateTargetMachine',V,[V,S,S,S,I,I,I],target,triple,b'generic',b'',2,0,0)
def assemble(code,file):
 m=call('ModuleCreateWithName',V,[S],b'seu884L')
 call('SetTarget',None,[V,S],m,triple)
 data=code.encode()
 call('SetModuleInlineAsm2',None,[V,S,V],m,data,len(data))
 if call('TargetMachineEmitToFile',I,[V,V,S,I,V],tm,m,file.encode(),1,c.byref(err)):
  raise RuntimeError(err.value)
 call('DisposeModule',None,[V],m)
run('gcc -std=c11 -Wall -Werror -fno-strict-aliasing -ffreestanding -fpie -fshort-wchar -mabi=ms -mno-red-zone -maccumulate-outgoing-args -fno-asynchronous-unwind-tables -O2 -S seu884L.c')
lines=[];storage=[]
for line in P('seu884L.s').read_text().splitlines():
 s=line.strip()
 if s.startswith('.base64'): line='.byte '+','.join(str(b) for b in __import__('base64').b64decode(s.split('"')[1]))
 if s.startswith(('.size','.type','.ident','.local','.file','.section\t.note')):continue
 if s.startswith('.section'):
  line='.text' if '.text' in s else '.section .rdata,"dr"'
 if s.startswith('.comm'):
  n,size,alignment=s.split()[1].split(',')
  storage.append(f".bss\n.balign {alignment}\n{n}: .zero {size}")
  continue
 lines.append(line.replace('api_','__imp_').replace('.value\t','.short\t').replace('.string\t','.asciz\t'))
lines.extend(storage)
lines.append('.section .rdata,"dr"\n.incbin "LICENSE"\n')
assemble('\n'.join(lines),'studio.obj')
from icon_resource import resources
assemble(resources(),'icon.obj')
libs=['icon.obj']
# Generate import libraries for system DLLs from the public symbol names.
for dll,names in apis.items():
 P(dll+'.def').write_text('LIBRARY '+dll+'.dll\nEXPORTS\n'+'\n'.join(names.split())+'\n')
 assemble('.text\n'+''.join(f'.globl {n}\n{n}: ret\n' for n in names.split()),'exports.obj')
 run(f'ld -mi386pep --dll --out-implib {dll}.a {dll}.def exports.obj -o exports.tmp')
 P('exports.tmp').unlink()
 libs.append(dll+'.a')
run('ld -mi386pep --no-insert-timestamp --subsystem windows:6.0 --dynamicbase --nxcompat --high-entropy-va -e start -o seu884L.exe studio.obj '+' '.join(libs))
