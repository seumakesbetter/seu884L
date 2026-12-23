import subprocess,sys
sys.path.insert(0,sys.argv[1])
from open_kb884l.protocol import KB884LController
from open_kb884l.hid_transport import MockTransport
from open_kb884l.layout import KB884L_KEYS
subprocess.run('gcc -fsanitize=undefined test.c -lm -o check'.split(),check=True)
b=subprocess.check_output(['./check'])
assert len(b)==960*650
for off in range(0,len(b),650):
 raw=b[off:off+650]
 payload=b''.join(raw[j+1:j+65] for j in range(65,585,65))
 colors={payload[j]:tuple(payload[j+1:j+4]) for j in range(0,332,4)}
 assert set(colors)=={k.light_index for k in KB884L_KEYS}|{82}
 if off>=840*650:assert set(colors.values())=={(14,27,41)}
 t=MockTransport()
 assert KB884LController(t).apply_per_key_live(colors)
 assert b''.join(b'\0'+p for p in t.sent_features)==raw
print('960 frames OK')
