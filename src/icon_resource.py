# COFF resource tree for RT_ICON and RT_GROUP_ICON
import struct,pathlib
P=pathlib.Path
def resources():
 data=P('seu884L.ico').read_bytes()
 count=int.from_bytes(data[4:6],'little')
 group=data[:6];images=[]
 for i in range(count):
  entry=data[6+i*16:22+i*16]
  size,offset=struct.unpack_from('<II',entry,8)
  images.append(data[offset:offset+size])
  group+=entry[:12]+struct.pack('<H',i+1)
 code=['.section .rsrc,"dr"','root:']
 def tree(rows):
  code.append(f'.long 0,0,0\n.short 0,{len(rows)}')
  for key,label,sub in rows:code.append(f'.long {key},{label}-root+{sub<<31}')
 tree([(3,'icons',1),(14,'group',1)])
 code.append('icons:')
 tree([(i+1,f'lang{i}',1) for i in range(count)])
 code.append('group:')
 tree([(101,f'lang{count}',1)])
 for i in range(count+1):
  code.append(f'lang{i}:')
  tree([(0,f'desc{i}',0)])
 for i,image in enumerate(images+[group]):
  code.append(f'desc{i}: .rva content{i}\n.long {len(image)},0,0')
 for i,image in enumerate(images+[group]):
  P(f'icon{i}.bin').write_bytes(image)
  code.append(f'.balign 4\ncontent{i}: .incbin "icon{i}.bin"')
 return '\n'.join(code)+'\n'
