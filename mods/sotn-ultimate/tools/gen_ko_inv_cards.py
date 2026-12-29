# SPDX-License-Identifier: AGPL-3.0-or-later
# 뒤집힌 성 이름 카드: 앞 성 카드와 같은 꼴(작은 영문 · 선 · 한글 붓글씨). 결과 ko_data/cards/R*_ko.png
import sys,os,json,subprocess
os.environ.setdefault('KO_WK',os.getcwd()+'/ko_data'); sys.path.insert(0,'mods/sotn-ultimate/tools')
import gen_ko_cards as C, numpy as np
from PIL import Image,ImageDraw,ImageFont
EB=os.environ.get('KO_EN_BINS','build/us') # 아직 영어 카드인 BIN 들
FN=os.path.join(os.environ.get('KO_FONTS','ko_data/fonts'),'KOTRA_SONGEULSSI.otf'); Q=8
T=[('RNO0','rno0',0x456B0,'비광석 복도'),('RNO1','rno1',0x32960,'이계 측 외벽'),('RLIB','rlib',0x2C54C,'금서보관고'),('RCAT','rcat',0x3D88C,'공중묘지'),('RNO2','rno2',0x40670,'사익의 방'),('RCHI','rchi',0x245A8,'동굴'),
 ('RDAI','rdai',0x3DF58,'이단예배당'),('RNO4','rno4',0x51B3C,'천정수맥'),('RARE','rare',0x3051C,'안쪽 투기장'),('RTOP','rtop',0x2BE08,'뒤집힌 성 최하부'),('RNZ0','rnz0',0x36590,'흑마술 연구동'),('RNZ1','rnz1',0x36838,sys.argv[1] if len(sys.argv)>1 else '뒤집힌 시계탑'),
 ('TE3','rgdn',0x4867C,'지옥 정원'),('TE4','rprs',0x2DCE8,'영혼의 감옥')] # (the Saturn's two: the Hell Garden and the Soul Prison, in the TE3 / TE4 files)
if os.environ.get('KO_ONLY'): T=[t for t in T if t[0] in os.environ['KO_ONLY'].split(',')]
def han(txt,s,sw,adv,sp):
    t=ImageFont.truetype(FN,int(s*Q)); x=20*Q; im=Image.new('L',(400*Q,70*Q)); d=ImageDraw.Draw(im)
    for c in txt:
        if c==' ': x+=int(sp*Q); continue
        d.text((x,10*Q),c,font=t,fill=255,stroke_width=int(sw*Q),stroke_fill=255); x+=int(t.getlength(c)*adv)
    im=im.crop(im.getbbox()); w,h=im.size; return np.asarray(im.resize((round(w/Q),round(h/Q)),Image.BOX)).astype(float)/255
OFFM={'RCAT':4,'RNZ0':3}
def eng(b,scale,off=0):
    a=np.frombuffer(b,np.uint8).reshape(128,128).astype(float)/15; full=np.zeros((64,240)); full[:,0:128]=a[:64]; full[:,112:240]=np.maximum(full[:,112:240],a[64:])
    rows=np.where(full.any(1))[0]; cut=[rows[0]]+[y for p,y in zip(rows,rows[1:]) if y-p>1]; parts=[]
    # 이어진 획끼리 묶어 가운데 높이로 줄을 가름
    lab=np.zeros(full.shape,int); comp=[]; 
    for y0,x0 in zip(*np.where(full>0.12)):
        if lab[y0,x0]: continue
        n=len(comp)+1; st=[(y0,x0)]; lab[y0,x0]=n; pts=[]
        while st:
            y,x=st.pop(); pts.append((y,x))
            for dy in (-1,0,1):
                for dx in (-1,0,1):
                    u,v=y+dy,x+dx
                    if 0<=u<64 and 0<=v<240 and not lab[u,v] and full[u,v]>0.12: lab[u,v]=n; st.append((u,v))
        comp.append(pts)
    two=rows[-1]-rows[0]>34; mid=(rows[0]+rows[-1])/2+off; L2=[np.zeros_like(full),np.zeros_like(full)]
    for pts in comp:
        cy=np.mean([p[0] for p in pts]); k=1 if two and cy>mid else 0
        tall=two and max(p[0] for p in pts)-min(p[0] for p in pts)>26
        for y,x in pts: L2[(1 if y>mid else 0) if tall else k][y,x]=full[y,x]
    out=[l for l in L2 if l.any()]
    base=[]
    for l in out:
        yy=np.where(l.any(1))[0]; x=np.where(l.any(0))[0]; r=l[yy[0]:yy[-1]+1,x[0]:x[-1]+1]; d=r.sum(1); base.append(int(np.max(np.where(d>d.max()*0.45)[0]))); parts.append(r) # 밑줄(글자 바닥)
    top=max(base); parts=[np.vstack([np.zeros((top-b0,r.shape[1])),r]) for b0,r in zip(base,parts)]
    H=max(r.shape[0] for r in parts); W=sum(r.shape[1] for r in parts)+10*(len(parts)-1); L=np.zeros((H,W)); x=0
    for r in parts: L[:r.shape[0],x:x+r.shape[1]]=r; x+=r.shape[1]+10
    im=Image.fromarray((L*255).astype('uint8')); return np.asarray(im.resize((max(1,round(W*scale)),max(1,round(H*scale))),Image.LANCZOS)).astype(float)/255, len(out)
def card(b,txt,lv=16,es=.6,s=20,sw=.5,off=0):
    # 게임은 40줄(SN_ROWS)만 그림: 영문 0~11 · 선 · 한글이 39줄 안에
    e=es
    while True:
        E,n=eng(b,e,off); r=np.where((E>0.1).any(1))[0]; E=E[r[0]:r[-1]+1]
        if E.shape[0]<=12: break
        e-=.02
    sc=s
    while True:
        K=han(txt,sc,sw,1.0,7)
        if K.shape[1]<=170 and E.shape[0]+4+K.shape[0]<=40: break
        sc-=.25
    F=np.zeros((50,240)); y=0; w=max(E.shape[1],K.shape[1]); cx=128
    F[y:y+E.shape[0],cx-E.shape[1]//2:cx-E.shape[1]//2+E.shape[1]]=E; ln=E.shape[0]+1; x0,x1=cx-w//2-3,cx+w//2+3
    F[ln,x0:x1]=1; F[ln,x0:x0+4]=5/15; F[ln,x0+4:x0+8]=10/15; F[ln,x1-4:x1]=5/15; F[ln,x1-8:x1-4]=10/15
    hy=ln+3; assert hy+K.shape[0]<=40,(txt,hy,K.shape); F[hy:hy+K.shape[0],cx-K.shape[1]//2:cx-K.shape[1]//2+K.shape[1]]=K
    q=np.round(np.clip(F*1.15,0,1)*15); st=15/(lv-1); q=np.round(np.round(q/st)*st).astype(np.uint8); q[ln,x0:x0+4]=5
    a=np.zeros((128,128),np.uint8); a[0:50,0:120]=q[:,0:120]; a[64:114,8:128]=q[:,120:240]; return a.tobytes(),q,sc
os.makedirs('/tmp/inv',exist_ok=True); open('/tmp/inv/c.mjs','w').write(C.MJS)
def size(bl):
    man=[]
    for k,b in bl.items(): open('/tmp/inv/'+k,'wb').write(b); man.append({'name':k,'idx':'/tmp/inv/'+k})
    json.dump(man,open('/tmp/inv/m.json','w')); subprocess.run(['node','--no-warnings','/tmp/inv/c.mjs',os.getcwd(),'/tmp/inv/m.json','/tmp/inv/o.json'],check=True); return {k:len(v)//2 for k,v in json.load(open('/tmp/inv/o.json')).items()}
pal=Image.open('ko_data/cards/NZ1_ko.png').getpalette(); EN={k:C.decode_card('disks/us/ST/%s/%s.BIN'%(k,k) if os.path.exists('disks/us/ST/%s/%s.BIN'%(k,k)) else 'build/us/%s.BIN'%k,o) if False else C.decode_card(EB+'/%s.BIN'%k,o) for k,st,o,t in T}
import hashlib
OLD=json.load(open('ko_data/cards/inv_cards.json',encoding='utf-8')) # 영어 카드의 길이(한 번 잰 것)
def slen(k,o):
    n=OLD[k]['len']; return n,open(EB+'/%s.BIN'%k,'rb').read()[o:o+n]
slot={}; J={}
for k,st,o,t in T:
    n,raw=slen(k,o); slot[k]=n; J[k]={'stage':st,'text':t,'head':raw[:16].hex(),'len':n,'sha':hashlib.sha256(raw).hexdigest()}
json.dump({**OLD,**J},open('ko_data/cards/inv_cards.json','w'),ensure_ascii=False,indent=1); S=Image.new('L',(3*490,5*112)); d=ImageDraw.Draw(S); f=ImageFont.load_default()
for i,(k,st,o,t) in enumerate(T):
    ok=None
    for lv,es,s in ((16,.5,20),(9,.5,20),(6,.5,20),(6,.5,19),(4,.5,20),(4,.5,19),(4,.5,18),(4,.45,17.5),(3,.45,18),(3,.45,17.5),(3,.45,17),(3,.4,17),(2,.5,17)):
        b,q,sc=card(EN[k],t,lv,es,s,.5,OFFM.get(k,0)); z=size({k:b})[k]
        if z<=slot[k]: ok=(lv,es,sc,z); break
    print(k,t,'자리',slot[k],ok or ('안 들어감 %d'%z)); im=Image.frombytes('P',(128,128),b); im.putpalette(pal); im.save('ko_data/cards/%s_ko.png'%k)
    v=Image.fromarray((q*17).astype('uint8')).resize((480,100),0); S.paste(v,((i%3)*490,(i//3)*112+10)); d.text(((i%3)*490,(i//3)*112),k+' '+str(ok),font=f,fill=255)
if os.environ.get('KO_SHEET'): S.save(os.environ['KO_SHEET']) # 열두 장 한눈에
