import glob,json
rows={}
for path in sorted(glob.glob("*.tsv")):
 for line in open(path,encoding="utf-8").read().splitlines():
  if not line:continue
  row=line.split('|')
  assert len(row)==5 and all(row),line
  rows[row[0]]=row
with open("dictionary.h","w",encoding="utf-8") as f:
 for k,row in sorted(rows.items()):
  print('{'+','.join('L'+json.dumps(s,ensure_ascii=False) for s in row)+'},',file=f)
