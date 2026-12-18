"""Offline pixel artwork exporter only. No game logic."""
from PIL import Image, ImageDraw,ImageFont
from math import sin,cos,pi
import random
import sys
m=int(sys.argv[1])
random.seed(7+m)
P=['030912','071322','0a1c30','102a40','183e55','225a70','31758b','50b4cf','4ce7ff','c6faff','ffffff','62ffad','ffc456','ff516b','c486ff','7fa5bf','12362d','227755','35cb80','173557','25609b','479dea','8ad6ff','2e2048','653b98','9555e0','efbcff','402635','8d2b48','db3457','ff9182','fff0a3','3f2a1b','985321','e69737','4d6173','8baabe','dfeefa','091827','0b2236','102f46','184661','19627f','168bb0','103d4e','193452','0f243b','07111e']
if m:
 for k,h in zip([1,2,3,4,5,6,7,8,38,40],[
 ['071a19','09291f','103c34','155343','1c7156','399e78','55dbad','7affac','09201c','103c32'],
 ['100c20','1a1332','2b2149','382a56','593580','8657ae','c68aff','e3afff','170e29','2b2048'],
 ['1c0c13','2d1019','431b23','582431','733342','ad4951','fa8064','ffbc8b','230e18','38141f']][m-1]):P[k]=h
pal=bytes(v for h in P for v in bytes.fromhex(h)).ljust(768,b'\0')
def canvas(w,h,c=0):
 global im,d
 im=Image.new('P',(w,h),c);im.putpalette(pal);d=ImageDraw.Draw(im)
def rect(x,y,w,h,c):d.rectangle((x,y,x+w-1,y+h-1),fill=c)
def line(p,c,w=1):d.line(p,fill=c,width=w)
def poly(p,c):d.polygon(p,fill=c)
def orb(x,y,r,c):d.ellipse((x-r,y-r,x+r,y+r),fill=c)
def hexagon(x,y,r,c):poly([(round(x+r*sin(a*pi/3)),round(y+r*cos(a*pi/3))) for a in range(6)],c)
def panel(x,y,w,h,c,b):
 for k,t in [(0,b),(1,c)]:
  a=x+k;v=y+k;e=x+w-1-k;f=y+h-1-k
  poly([(a+6,v),(e-6,v),(e,v+6),(e,f-6),(e-6,f),(a+6,f),(a,f-6),(a,v+6)],t)
def label(x,y,s,c,size=13):
 font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf',size)
 d.text((x,y),s,font=font,fill=c,anchor='lt')
canvas(640,480,1)
for y in range(80,400,32):
 for x in range(0,640,32):
  rect(x,y,32,32,3);rect(x+1,y+1,31,31,random.choice([1,38,38,2]))
  rect(x,y,2,2,5)
for i in range(74):
 x=random.randrange(625);y=random.randrange(84,360)
 for j in range(random.choice([1,2,3])):
  a=x+j*4;line([(a,y),(a,y+12),(a+9,y+21),(a+9,y+32)],random.choice([3,4,44]));orb(a+9,y+32,1,5)
for x,y in [(16,270),(110,94),(305,150),(460,336),(553,365),(510,102),(335,288),(253,104),(580,251),(32,346)]:
 for i in range(-8,10,4):
  rect(x+i,y-14,2,28,5);rect(x-14,y+i,28,2,5)
 rect(x-10,y-10,21,21,4);rect(x-9,y-9,19,19,1);rect(x-6,y-6,13,13,3);rect(x-6,y-6,2,2,7)
# Hand-authored map vertices exported to the renderer as tile tables.
verts=[[(0,1),(6,1),(6,5),(2,5),(2,8),(13,8),(13,3),(19,3)],
 [(0,1),(6,1),(6,6),(3,6),(3,8),(13,8),(13,5),(16,5),(16,3),(19,3)],
 [(0,1),(6,1),(6,5),(4,5),(4,8),(13,8),(13,2),(17,2),(17,3),(19,3)],
 [(0,1),(6,1),(6,6),(5,6),(5,8),(13,8),(13,6),(15,6),(15,3),(19,3)]][m]
path=[(x*32+16,y*32+96) for x,y in verts]
path[0]=(0,128);path[-1]=(639,192)
cells=[]
for (x,y),(u,v) in zip(verts,verts[1:]):
 while (x,y)!=(u,v):
  cells.append(x+20*y)
  x+=(u>x)-(u<x);y+=(v>y)-(v<y)
cells.append(79)
with open('MAPS.INC','w' if m==0 else 'a') as f:
 f.write('route%d db '%m+','.join(map(str,[len(cells),cells.index(173)]+cells+[255]*(48-len(cells))))+'\n')
for y,n in [(224,6),(384,14)]:
 line([(0,y),(32*n-1,y)],4,12)
 for x in range(6,n*32,16):rect(x,y-1,6,2,6)
for w,c in [(32,0),(30,6),(28,3),(24,5),(22,40),(16,3)]:
 line(path,c,w)
 for x,y in path[1:-1]:orb(x,y,w//2-1,c)
for (x,y),(u,v) in zip(path,path[1:]):
 a=(u>x)-(u<x);b=(v>y)-(v<y)
 for k in range(16,abs(u-x)+abs(v-y)-8,24):
  X=x+k*a;Y=y+k*b
  for z,c in [(-3,5),(0,7)]:
   line([(X+(z-3)*a-5*b,Y+(z-3)*b+5*a),(X+(z+2)*a,Y+(z+2)*b),(X+(z-3)*a+5*b,Y+(z-3)*b-5*a)],c,2)
rect(0,0,640,80,0);rect(0,79,640,1,6);rect(0,400,640,80,0);rect(0,400,640,1,6)
for x,w,t in [(8,140,'SCORE'),(154,174,'SERVER HP'),(334,142,'WAVE'),(482,150,'CREDITS')]:
 panel(x,6,w,46,2,5);label(x+12,12,t,7,13)
label(13,60,'FIREWALL FORTRESS',9,15);label(176,61,'MAP '+str(m+1),7,13)
for i,(name,c) in enumerate(zip(['1  FIREWALL','2  ANTIVIRUS','3  IPS','4  IDS','5  HONEYPOT'],[8,11,22,14,12])):
 x=6+126*i;panel(x,407,122,42,2,5);label(x+36,415,name,c,11);label(x+36,431,['50 CR','100 CR','150 CR','75 CR','125 CR'][i],9,12)
label(8,460,'Arrows Move   Enter Build   Space Start   I Info   U Upgrade   R Sell   P Pause   Esc Menu',15,11)
out=bytearray(bytes(c//4 for c in pal)+im.tobytes())
im.save(f'board{m}.png')
for t in range(1,14):
 canvas(32,32)
 if t<=5:
  c=[8,11,22,14,12][t-1];dark=[5,17,20,24,33][t-1]
  for x in [4,22]:
   rect(x,20,6,9,35);rect(x,20,6,2,36);rect(x+1,26,4,2,c)
  for r,k in [(13,1),(12,35),(10,3),(9,dark),(7,1)]:orb(15,17,r,k)
  if t==1:
   for z,k in [(0,8),(2,20),(4,21)]:
    poly([(4+z,7+z),(15,2+z),(26-z,7+z),(24-z,18),(15,27-z),(6+z,18)],k)
   poly([(15,7),(21,10),(20,16),(15,22)],9);line([(10,10),(15,7),(21,10)],10)
  if t==2:
   for r,k in [(10,17),(8,18),(6,11),(4,9),(2,10)]:orb(15,13,r,k)
   rect(13,3,5,8,11);rect(14,2,3,6,10)
  if t==3:
   for x in [8,18]:
    rect(x,3,6,17,35);rect(x,5,2,13,36);rect(x,2,6,4,21);rect(x+1,2,4,2,9)
   rect(7,16,18,7,20);rect(9,17,14,2,22);rect(12,21,8,2,8)
  if t==4:
   for r,k in [(10,24),(8,25),(6,23)]:orb(15,13,r,k)
   line([(9,19),(22,6)],26,2);orb(22,6,3,14);orb(22,6,1,10)
  if t==5:
   for r,k in [(13,12),(11,33),(8,34),(6,12),(3,31)]:hexagon(15,14,r,k)
 elif t==6:
  for i in range(8):
   a=i*pi/4;x=int(15+12*cos(a));y=int(15+12*sin(a));line([(15,15),(x,y)],29,2);orb(x,y,2,13)
  orb(15,15,9,13);orb(15,15,7,28);rect(10,13,3,3,10);rect(17,13,3,3,10);rect(13,19,4,1,30)
 elif t==7:
  for i in range(5):
   x=5+i*5;y=[21,16,12,12,16][i];orb(x,y,5,14);orb(x,y,3,24);orb(x-1,y-2,1,26)
  rect(24,14,3,2,10)
 elif t==8:
  hexagon(15,15,14,34);hexagon(15,15,11,32);rect(8,10,15,12,33);rect(9,12,13,3,12);rect(13,18,5,3,31)
 elif t==9:
  poly([(2,15),(15,5),(29,15),(15,25)],14);orb(15,15,8,23);orb(15,15,4,26);orb(15,15,2,1)
 elif t==10:
  for y in [7,14,21]:
   for x,a in [(8,-1),(23,1)]:line([(x,y),(x+a*5,y-2),(x+a*7,y+4)],13,2)
  panel(5,3,22,25,28,13);rect(8,7,16,14,0);rect(9,10,5,5,13);rect(18,10,5,5,13);rect(10,11,3,2,10);rect(19,11,3,2,10)
  for x in range(10,23,4):rect(x,19,2,5,30)
 else:
  c=[11,12,13][t-11];panel(1,1,30,30,3,c)
  for y in [5,13,21]:
   rect(5,y,22,6,0);rect(7,y+2,12,2,6);rect(22,y+2,3,2,c)
 out+=im.tobytes()
open(f'MAP{m}.ART','wb').write(out)
# Separate 48px boss with mechanical legs, armored shell and bright core.
canvas(48,48)
for y in [11,21,31]:
 for x,a in [(13,-1),(34,1)]:
  line([(x,y),(x+a*8,y-4),(x+a*11,y+5)],28,4)
  line([(x,y-1),(x+a*8,y-5),(x+a*11,y+4)],13,2)
  orb(x+a*8,y-4,2,30)
panel(8,4,32,36,28,13);panel(11,7,26,29,27,29)
rect(14,11,20,15,0)
for x in [15,26]:
 rect(x,15,7,7,29);rect(x+1,16,5,4,30);rect(x+2,16,3,2,10)
for x in range(15,35,5):rect(x,28,3,8,13)
rect(18,5,12,2,30)
with open(f'MAP{m}.ART','ab') as f:f.write(im.tobytes())

with open(f'MAP{m}.ART','ab') as f:
 for t in range(3):
  canvas(32,32)
  if t==0:
   for x,y in [(10,10),(19,10),(14,19),(22,20)]:orb(x,y,7,17);orb(x,y,5,11);orb(x,y,3,16)
  elif t==1:
   for x in [4,11,18]:line([(x,6),(x+8,15),(x,24)],22,3)
  else:
   hexagon(15,16,14,14);hexagon(15,16,12,23);rect(8,12,16,6,13);rect(12,21,8,2,26)
  f.write(im.tobytes())

# Static indexed title backdrop. The game draws controls and animation.
if m==0:
 canvas(640,480,1)
 for y in range(0,480,12):
  for x in range(0,640,12):rect(x,y,1,1,3)
 for flip in [0,1]:
  for j in range(10):
   x=j*11+6; y=52+j*9
   pts=[(0,y),(x,y),(x+22,y+22),(x+22,y+42)]
   if flip:pts=[(u,432-v) for u,v in pts]
   line(pts,[4,3,3,5][j%4]);orb(*pts[-1],2,6)
 panel(14,14,612,452,1,4)
 # Side rails and symmetric traces
 for j in range(8):
  for flip in [0,1]:
   x=23+j*9;y=86+j*12
   pts=[(16,y),(x,y),(x+16,y+16),(x+16,y+42)]
   if flip:pts=[(344-u,v) for u,v in pts]
   line(pts,[3,4,5,3][j%4]);orb(*pts[-1],2,6)
 for r,c in [(83,3),(74,5),(69,2)]:
  d.ellipse((172-r,141-r,172+r,141+r),outline=c,width=1)
 for j in range(36):
  a=pi*j/18
  line([(172+int(r*cos(a)),141+int(r*sin(a))) for r in [78,82]],8 if j%3==0 else 5,2)
 for k,c in [(1,8),(.94,5),(.88,1),(.81,4),(.78,2)]:
  poly([(172+int(k*x),141+int(k*y)) for x,y in [(0,-61),(54,-41),(48,13),(37,35),(0,62),(-37,35),(-48,13),(-54,-41)]],c)
 d.arc((156,109,188,146),180,360,fill=9,width=6)
 rect(156,126,6,13,9);rect(183,126,6,13,9)
 panel(148,133,49,34,8,9);orb(172,146,5,1);rect(170,146,5,12,1)
 def center(cx,y,s,col,size):
  f=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf',size)
  d.text((cx,y),s,font=f,fill=col,anchor='mt')
 center(172,236,'FIREWALL',9,44);center(172,278,'FORTRESS',12,44)
 center(172,329,'D E F E N D   /   S U R V I V E',7,12)
 panel(41,363,262,44,2,5)
 panel(335,38,271,370,2,5)
 label(353,55,'COMMAND MENU',8,17);label(547,57,'V3.1',15,14)
 rect(350,81,240,1,5)
 label(38,30,'01  /  NETWORK DEFENSE',7,12)
 rect(30,420,578,1,5)
 center(320,436,'UP / DOWN   NAVIGATE       ENTER   SELECT       ESC   EXIT',9,14)
 open('MENU.ART','wb').write(im.tobytes())
