import subprocess,statistics
for n in (128,768,1536):
 d=[[],[]]
 for j in range(8):
  for k in [j%2,1-j%2]:
   out=subprocess.check_output(['taskset','-c','8',['./base','./opt'][k],str(n)],text=True).splitlines()
   d[k].append([float(l.split()[0]) for l in out])
   if j==0 and k==0: ref=[l.split()[1] for l in out]
   assert [l.split()[1] for l in out]==ref
 print(n,[(round(statistics.median(x),3),round(statistics.median(y),3),round(statistics.median(x)/statistics.median(y),2)) for x,y in zip(zip(*d[0]),zip(*d[1]))],flush=True)
