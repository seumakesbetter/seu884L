import sys,subprocess,io,random
sys.path.insert(0,sys.argv[1])
from PIL import Image, ImageDraw
from open_kb884l.lcd import build_lcd_chunks,load_lcd_frames
from tempfile import TemporaryDirectory
from pathlib import Path
subprocess.run('gcc -fshort-wchar -O1 -fno-strict-aliasing -fsanitize=undefined -fno-sanitize-recover=all lcd_test.c -lm -o lcd_test'.split(),check=True)
def compare(path):
 data=Path(path).read_bytes()
 ref=b''.join(build_lcd_chunks(load_lcd_frames(str(path)),big_endian=False))
 actual=subprocess.check_output(['./lcd_test'],input=data)
 assert actual==ref, (len(ref),len(actual),next((i for i,(a,b) in enumerate(zip(ref,actual)) if a!=b),None))
 subprocess.run(['./lcd_test','mock'],input=data,check=True)
 print(Path(path).name,len(ref)//4096,'chunks OK')
with TemporaryDirectory() as d:
 p=Path(d)/'pattern.gif'
 for count in (1,12,255,256):
  frames=[]
  for i in range(count):
   im=Image.new('RGB',(160,96),'black')
   ImageDraw.Draw(im).rectangle((i%145,6,i%145+12,61),fill=(255,i%255,45))
   frames.append(im)
  frames[0].save(p,save_all=True,append_images=frames[1:],duration=[30+(i%15)*10 for i in range(count)],loop=0,disposal=1)
  if count>255:assert subprocess.run(['./lcd_test'],input=p.read_bytes()).returncode==3
  else:compare(p)
 rng=random.Random(7)
 im=Image.frombytes('RGB',(160,96),rng.randbytes(160*96*3));im.save(p,interlace=True)
 compare(p)
 for n in (0,5,13,35,100,len(p.read_bytes())-2):
  assert subprocess.run(['./lcd_test'],input=p.read_bytes()[:n]).returncode==2
for path in sys.argv[2:]:compare(path)
with TemporaryDirectory() as d:
 p=Path(d)/'scaled.gif'
 for size in ((1,1),(32,256),(640,480),(1024,64)):
  Image.new('RGB',size,(253,32,8)).save(p)
  subprocess.run(['./lcd_test','mock'],input=p.read_bytes(),check=True)
 for disposal in (2,3):
  frames=[]
  for x in (0,30,50,100):
   im=Image.new('RGBA',(160,96),(0,0,0,0))
   ImageDraw.Draw(im).rectangle((x,30,x+14,45),fill=(0,255,180,255))
   frames.append(im)
  frames[0].save(p,save_all=True,append_images=frames[1:],duration=80,disposal=disposal,transparency=0)
  compare(p)
print("Scale, crop, disposal, transparency OK")
