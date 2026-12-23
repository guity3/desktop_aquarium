import re
from openpyxl import Workbook
from openpyxl.styles import Font,PatternFill,Alignment,Border,Side
from openpyxl.formatting.rule import FormulaRule
from openpyxl.worksheet.datavalidation import DataValidation
from PIL import Image as PI
from openpyxl.drawing.image import Image as XI
from openpyxl.drawing.spreadsheet_drawing import OneCellAnchor,AnchorMarker
from openpyxl.drawing.xdr import XDRPositiveSize2D
from openpyxl.utils.units import pixels_to_EMU as E
from openpyxl.utils import get_column_letter as L
import tempfile
TMP=tempfile.mkdtemp()
src=open('game.h').read()
REAL=src # the first table of each name is the real one
def rows(name,end): a=REAL.index(name); return REAL[a:REAL.index(end,a)]
_s=[(m[0],float(m[1]),int(m[2]),*[float(x) for x in m[3:11]],m[11]) for m in re.findall(r'\{"([^"]+)",\s*([\d.e]+),\s*(\d+),\s*'+r'([\d.]+),\s*'*8+r'"([^"]+)"\}',rows('Spec SPEC[]','};'))]; assert len(_s)==10
OLD=[m[4] for m in _s]; FOOD=[m[5] for m in _s]; EXTRA=[m[6]/100 for m in _s]
S=[(m[0],m[1],m[2],m[3],*m[7:]) for m in _s] # name, price, coin, every, life, length, speed, meal, blurb
_c=[(a,int(b),float(c)) for a,b,c in re.findall(r'\{"([^"]+)",(\d+),([\d.]+)\}',rows('CoinSpec COINS[]',';\n'))]; assert len(_c)==11
C=[(a,b) for a,b,c in _c]; MINS=[c for a,b,c in _c]
VC=[("Orange","Red","Metallic Green")]*5+[("Copper","Silver","Gold")]*3+[("White","Black","Metallic Blue")]*2
HX={"Orange":"FF8A24","Red":"E8323C","Metallic Green":"1FAE5B","Copper":"C8743C","Silver":"C3CED8","Gold":"F2B92C","White":"FAFCFF","Black":"23262E","Metallic Blue":"2F6FE0"}
CX=["D07F42","D3DDE6","FFCB3D","1FAE5B","D9293A","2F6FE0","2A2D36","E7C6FF","BFEEFF","2B2F3D","F7D6FF"]
F='Arial'; P=lambda c:PatternFill('solid',fgColor=c); navy,teal,yel,grey=P('0E2536'),P('2C6E8F'),P('FFF9D6'),P('EEF3F6'); t_=Side(style='thin',color='D3DDE3'); box=Border(left=t_,right=t_,top=t_,bottom=t_)
def head(ws,r,c,t,f=navy): x=ws.cell(r,c,t); x.font=Font(name=F,size=10,bold=True,color='FFFFFF'); x.fill=f; x.alignment=Alignment(wrap_text=True,horizontal='center',vertical='center'); x.border=box
def put(ws,r,c,v,fmt=None,color='000000',fill=None,al='right',bold=False,wrap=False):
    x=ws.cell(r,c,v); x.font=Font(name=F,size=10,color=color,bold=bold); x.alignment=Alignment(horizontal=al,vertical='center',wrap_text=wrap); x.border=box
    if fmt:x.number_format=fmt
    if fill:x.fill=fill
    return x
def note(ws,a,t,it=False): ws[a]=t; ws[a].font=Font(name=F,size=10,italic=it,color='4A5F6C')
def title(ws,t,s): ws['A1']=t; ws['A1'].font=Font(name=F,size=16,bold=True,color='0E2536'); note(ws,'A2',s); ws.row_dimensions[1].height=26; ws.sheet_view.showGridLines=False
def dark(h): return sum(int(h[j:j+2],16)*w for j,w in((0,.3),(2,.59),(4,.11)))<130
wb=Workbook(); fs=wb.active; fs.title='Fish'; pc=wb.create_sheet('Pictures'); mc=wb.create_sheet('My Changes'); ru=wb.create_sheet('Rules')
# Rules
title(ru,'Rules in version 1.15','Coins, life stages, versions and hunting. The other sheets work from these numbers.')
for c,t in enumerate(['Level','Coin','Value','Lasts (minutes)','Blinks for the last'],1): head(ru,4,c,t)
for i,(n,v) in enumerate(C): r=5+i; put(ru,r,1,i+1,'0'); put(ru,r,2,n,al='left',fill=P(CX[i]),color='FFFFFF' if dark(CX[i]) else '000000'); put(ru,r,3,v,'#,##0',color='0000FF'); put(ru,r,4,MINS[i],'#,##0.0',color='0000FF'); put(ru,r,5,f'=D{r}*0.05','0.00 "min"',fill=grey)
for c,t in enumerate(['Life stage','Share of lifetime','Coin level compared with the fish','Needs food'],1): head(ru,18,c,t)
for i,(a,b,c,d) in enumerate([('Egg',.001,None,'No, needs no care'),('Baby',.019,-2,'Yes'),('Young',.08,-1,'Yes'),('Adult',.80,0,'Yes'),('Old',.10,1,'Yes')]): r=19+i; put(ru,r,1,a,al='left',bold=True); put(ru,r,2,b,'0.0%',color='0000FF'); put(ru,r,3,c if c is not None else 'No coins','+0;-0;0',color='0000FF'); put(ru,r,4,d,al='left')
for c,t in enumerate(['Version','Price multiplier','Lifetime multiplier','Coin levels added'],1): head(ru,26,c,t)
for i,(a,b,c) in enumerate([(1,1,0),(3,3,0),(30,25,0)]): r=27+i; put(ru,r,1,i+1,'0',al='center',bold=True); put(ru,r,2,a,'0"x"',color='0000FF'); put(ru,r,3,b,'0"x"',color='0000FF'); put(ru,r,4,c,'+0;-0;0',color='0000FF')
put(ru,31,1,'Pearl',al='left',bold=True); put(ru,31,2,.1,'0%',color='0000FF'); put(ru,31,3,'of the price, left when a fish dies of old age',al='left')
put(ru,32,1,'Extra coins',al='left',bold=True); put(ru,32,2,None); put(ru,32,3,'Version 2 sometimes drops 2 coins and version 3 sometimes drops 3. The chance is on the Fish sheet.',al='left')
for c,t in enumerate(['Hunter','Stage','What it eats'],1): head(ru,34,c,t)
small='Guppies, Goldfish and Tetras'; mid='Clownfish, Angelfish and Tangs'
for i,(a,b,c) in enumerate([('Piranha','Young','Baby '+small),('Piranha','Adult and Old','Young '+small),('Arapaima Gigas','Young','Young '+small+'; baby '+mid),('Arapaima Gigas','Adult and Old','Adult and old '+small+'; young '+mid),('Sturgeon','Young, Adult and Old','Adult and old '+small+', '+mid)]):
    r=35+i; put(ru,r,1,a,al='left',bold=True); put(ru,r,2,b,al='left'); put(ru,r,3,c,al='left'); ru.merge_cells(start_row=r,start_column=3,end_row=r,end_column=6)
ru.merge_cells('C34:F34')
for i,t in enumerate(['Eggs are never eaten. Baby hunters eat normal food. Hunters with nothing to eat go hungry, and an eaten fish leaves no pearl.','When a coin runs out of time, the chest saves 10% of its value. Hungry fish drop no coins but still age.','Fish keep dropping coins while the tank is hidden or the PC is off, and those coins run out as normal.','If a baby or young fish would drop a coin below Copper, it drops Copper. Old fish drop a better coin, but more slowly, so they earn up to about double.']): note(ru,f'A{41+i}',t)
for c,t in enumerate(['Length from','Spaces used','Meaning'],1): head(ru,46,c,t)
for i,(a,b,c) in enumerate([(0,1,'Under 110'),(110,2,'110 to 250'),(251,3,'251 to 374'),(375,5,'375 and up')]): put(ru,47+i,1,a,'0',color='0000FF'); put(ru,47+i,2,b,'0',color='0000FF'); put(ru,47+i,3,c,al='left')
note(ru,'A51','A fish takes the same space at every age. The Big trait does not change it. Fish can not be sold; they leave by old age or by being eaten.')
for c,w in zip('ABCDEF',(18,23,33,22,22,30)): ru.column_dimensions[c].width=w
for r in(4,18,26,34,46): ru.row_dimensions[r].height=32
VAL="Rules!$C$5:$C$15"
def stg(lv,k): return f"Rules!$B${19+k}*INDEX({VAL},MAX(1,MIN(11,{lv}+Rules!$C${19+k})))"
def life_e(lv,sec,h,old=None):
    a="("+"+".join(stg(lv,k) for k in(1,2,3))+f")/{sec}"
    b=stg(lv,4)+f"/{old}" if old else f"Rules!$B$23*MIN(INDEX({VAL},MIN(11,{lv}+1)),2*INDEX({VAL},MIN(11,{lv})))/{sec}"
    return f"({a}+{b})*{h}*3600"
# Fish
title(fs,'Desktop Aquarium 1.15: every fish and version','Upgrades are not included. "Earns" columns assume the fish is always fed and every coin is collected.')
H=['Fish','Version','Version colour','Price','Adult coin','Coin value','Seconds between coins','Seconds between coins when old','Old fish drop slower by','Chance of extra coins','Coins when lucky','Lifespan (hours)','Length','Spaces used','Swim speed','Keeps a hunter full (hours)','Food lasts (hours)','Earns per hour (adult)','Earns per hour, per space','Compared with next fish, version 1','Hours to earn back price (adult)','Total earned in a lifetime','Pearl','Lifetime profit','Unlocks when','Shop description','Core look']
LK=['Teal body, large spotted fan tail','Yellow body with scales, flowing fins','Silver-blue body with a bright blue stripe','Orange body, three white bands','Cream body, tall fins, dark stripes','Blue body with dark markings','Green body, white belly, spikes and spots','Grey body, red belly, sharp teeth','Long green body with big scales','Long grey body, bony plates and whiskers']
K={h:L(i) for i,h in enumerate(H,1)}; CN={h:i for i,h in enumerate(H,1)}; CALC=H[17:24]
for h in H: head(fs,4,CN[h],h,teal if h in CALC else navy)
P_,V_,G_,O_,X_,L_,SP_,EH,ES,TOT,PE=[K[h] for h in('Price','Coin value','Seconds between coins','Seconds between coins when old','Chance of extra coins','Lifespan (hours)','Spaces used','Earns per hour (adult)','Earns per hour, per space','Total earned in a lifetime','Pearl')]
for i,s in enumerate(S):
    b=5+i*3
    for v in range(3):
        r=b+v; vr=27+v; col=VC[i][v]; blue='0000FF'
        def w(h,val,fmt=None,**k): put(fs,r,CN[h],val,fmt,**k)
        w('Fish',s[0],al='left',bold=True); w('Version',v+1,'0',al='center'); w('Version colour',col,al='center',fill=P(HX[col]),color='FFFFFF' if dark(HX[col]) else '000000')
        base={'Price':(s[1],f'={P_}{b}*Rules!$B${vr}'),'Lifespan (hours)':(s[4],f'={L_}{b}*Rules!$C${vr}'),'Seconds between coins':(s[3],None),'Seconds between coins when old':(OLD[i],None),'Length':(s[5],None),'Swim speed':(s[6],None),'Keeps a hunter full (hours)':(s[7] or 'Not eaten',None),'Food lasts (hours)':(FOOD[i],None)}
        for h,(a,c) in base.items():
            if v==0: w(h,a,'#,##0',color=blue if a!='Not eaten' else '000000')
            else: w(h,c or f'={K[h]}{b}','#,##0')
        lv=f'({s[2]+1}+Rules!$D${vr})'; w('Adult coin',f"=INDEX(Rules!$B$5:$B$15,MIN(11,{lv}))",al='left'); w('Coin value',f'=INDEX({VAL},MIN(11,{lv}))','#,##0')
        w('Old fish drop slower by',f'={O_}{r}/{G_}{r}-1','0%',fill=grey)
        if v==0: w('Chance of extra coins',0,'0%;;"None"')
        elif v==1: w('Chance of extra coins',EXTRA[i],'0%',color=blue)
        else: w('Chance of extra coins',f'={X_}{b+1}','0%')
        w('Coins when lucky',v+1,'0'); mult=f'(1+{X_}{r}*({K["Coins when lucky"]}{r}-1))'
        w('Spaces used',f'=LOOKUP({K["Length"]}{r},Rules!$A$47:$A$50,Rules!$B$47:$B$50)','0',fill=grey)
        w('Earns per hour (adult)',f'={V_}{r}*3600/{G_}{r}*{mult}','#,##0',fill=grey); w('Earns per hour, per space',f'={EH}{r}/{SP_}{r}','#,##0',fill=grey)
        w('Compared with next fish, version 1',f'={ES}{r}/{ES}{b+3}' if i<9 else 'Last fish','0%',fill=grey)
        w('Hours to earn back price (adult)',f'={P_}{r}/{EH}{r}','#,##0.0',fill=grey); w('Total earned in a lifetime','='+life_e(lv,f'{G_}{r}',f'{L_}{r}',f'{O_}{r}')+'*'+mult,'#,##0',fill=grey)
        w('Pearl',f'={P_}{r}*Rules!$B$31','#,##0',fill=grey); w('Lifetime profit',f'={TOT}{r}+{PE}{r}-{P_}{r}','#,##0;-#,##0;0',fill=grey)
        q=S[i-1][0]; w('Unlocks when','From the start' if i==0 else 'You have owned a'+('n ' if q[0]=='A' else ' ')+q,al='left'); w('Shop description',s[8],al='left'); w('Core look',LK[i],al='left')
red=Font(color='C00000',bold=True); note(fs,'A36','"Coins when lucky" is how many coins drop when the chance of extra coins comes up. Otherwise 1 coin drops.',True)
for i,w_ in enumerate((16,9,16,15,19,11,11,12,11,10,9,11,9,9,9,14,11,12,12,14,14,17,14,17,31,24,42),1): fs.column_dimensions[L(i)].width=w_
fs.row_dimensions[4].height=60; fs.freeze_panes='C5'
# Pictures
title(pc,'Every fish in all three versions','Drawn from version 1.15. Pictures are not to scale, so use Length to compare sizes.')
for c,t in enumerate(['Fish','Version 1','Version 2','Version 3'],1): head(pc,4,c,t)
g=PI.open('pictures/fish.png').convert('RGB'); r=5
for i in range(10):
    put(pc,r,1,S[i][0],al='center',bold=True,wrap=True).font=Font(name=F,size=13,bold=True); put(pc,r+1,1,'Length %d'%S[i][5],al='center',color='4A5F6C')
    for k in range(3):
        n=i*3+k; x,y=n%6*260,n//6*200; p=TMP+'/v%02d.png'%n; g.crop((x,y,x+260,y+200)).save(p); im=XI(p); im.width,im.height=208,160; im.anchor=OneCellAnchor(_from=AnchorMarker(col=1+k,colOff=E(8),row=r-1,rowOff=E(3)),ext=XDRPositiveSize2D(E(208),E(160))); pc.add_image(im); put(pc,r,2+k,None,fill=P('CDEEF7')); put(pc,r+1,2+k,VC[i][k],al='center')
    pc.row_dimensions[r].height=125; pc.row_dimensions[r+1].height=20; r+=2
for c,w in zip('ABCD',(20,31.5,31.5,31.5)): pc.column_dimensions[c].width=w
pc.row_dimensions[4].height=24; pc.freeze_panes='B5'
# Traits
tr=wb.create_sheet('Traits',2); title(tr,'Special traits','Rolled once when an egg hatches. Each is rolled on its own, so one fish can have several.')
for c,t in enumerate(['Trait','Chance','About 1 in','Looks like','What it does','How to spot it'],1): head(tr,4,c,t)
gt=PI.open('pictures/traits.png').convert('RGB'); y0=600
for i,(a,p,w,h) in enumerate([('Big',.10,'50% larger, eats 50% more, and drops coins twice as fast.','Size'),('Lucky',.05,'Drops 2 coins at a time.','Golden eye'),('Hardy',.01,"Can't be eaten.",'Devil horns'),('Spawner',.001,'Has a baby instead of dropping a coin, when: it is an adult or old, there is another adult or old fish of the same type and version, the tank has no egg or baby of that type and version, and there is enough space. Otherwise it drops coins.','Maid hat'),('Immortal',.0001,"Can't be eaten or die, and needs no food. Stops ageing once it is a full-size adult.",'Halo')]):
    q=5+i; put(tr,q,1,a,al='left',bold=True).font=Font(name=F,size=12,bold=True); put(tr,q,2,p,'0.00%',color='0000FF',al='center'); put(tr,q,3,f'=1/B{q}','#,##0" eggs"',fill=grey,al='center'); put(tr,q,4,None,fill=P('CDEEF7')); put(tr,q,5,w,al='left',wrap=True); put(tr,q,6,h,al='left')
    f=f'{TMP}/tr{i}.png'; gt.crop((i*260,y0,i*260+240,y0+190)).save(f); im=XI(f); im.width,im.height=202,160; im.anchor=OneCellAnchor(_from=AnchorMarker(col=3,colOff=E(6),row=q-1,rowOff=E(3)),ext=XDRPositiveSize2D(E(202),E(160))); tr.add_image(im); tr.row_dimensions[q].height=125
put(tr,11,1,'Any trait',al='left',bold=True); put(tr,11,2,'=1-(1-B5)*(1-B6)*(1-B7)*(1-B8)*(1-B9)','0.0%',fill=grey,al='center'); put(tr,11,3,'=1/B11','"1 in "0.0',fill=grey,al='center')
for k,t in enumerate(["A Spawner's babies skip the egg, so they do not roll for traits.",'An Immortal hunter does not need to hunt. Traits do not affect the numbers on the other sheets.']): note(tr,f'A{13+k}',t)
for c,w in zip('ABCDEF',(14,11,14,30.5,58,16)): tr.column_dimensions[c].width=w
tr.row_dimensions[4].height=24
# Upgrades
ug=wb.create_sheet('Upgrades',3); title(ug,'Upgrades','Each aquarium has its own upgrades, shared by its front and back. Prices are for each next level in one aquarium.')
G=open('game.h').read(); num=lambda t:[float(x) for x in re.findall(r'-?[\d.]+(?:e\d+)?',t)]; arr=lambda n:num(re.search(n+r'\[\]\s*=\s*\{([^}]*)\}',G)[1])
U=[(a,float(b),float(c),{'TURTLE_MAX':6,'JELLY_MAX':4}.get(d) or int(d)) for a,b,c,d in re.findall(r'\{"([^"]+)",\s*([\d.]+),\s*([\d.]+),\s*(\w+)\}',G[G.index('UPS[NUP]'):G.index('What each level')])]; assert len(U)==12
fh,tc,hr,hh,cd,cf,cp,je,ju,mch=[arr(n) for n in('FEEDER_H','TURTLE_COIN','HERMIT_REACH','HORSE_HOLDS','CRAB_DIG','CRAB_FOOD','CLAM_PEARL','JELLY_EVERY','JELLY_UPTO','MAID_CHANCE')]
f0=lambda x:f'{x:,.0f}'
WH={'Bigger Handful':('More pellets per Ctrl-click.',lambda l:f'{1+l} pellets'),'Coin Magnet':('Coins in reach zoom to your cursor and are collected when they arrive.',lambda l:f'+{57*l}% reach'),'Auto-Feeder':('Feeds fish from a hopper you refill with Ctrl-click.',lambda l:f'{f0(fh[l])} h per refill'),'Helper Snail':('Crawls back and forth and picks up every coin it passes on the sand, even in tanks you can not see and while the game is off.',lambda l:f'{8-l} hours to cross the screen'),'More Room':('More space on each side of this aquarium.',lambda l:f'{8+2*l} spaces per side'),'Turtle':('Drops a coin every 8 minutes. Needs no food. Also works while you are away.',lambda l:C[int(tc[l])][0]),'Hermit Crab':('Shoos fish away from the bottom so they do not cover your coins.',lambda l:f'Reach {f0(hr[l])}'),'Seahorse':('Picks up coins that have used 30% of their time and keeps them safe, even in tanks you can not see. Point at it to collect.',lambda l:f'Holds {f0(hh[l])} coins'),'Crab':('Digs up coins that disappeared, best first (it remembers 100 per side), and throws food when fish are hungry.',lambda l:f'Every {f0(cd[l])} s, {f0(cf[l])} pellets'),'Clam':('Opens for 12 hours once every 7 days at a random time. Point at the pearl to collect it. The levels pay for themselves in 1, 2, 4, 8, 16, 32, 64 and 128 weeks.',lambda l:f'Pearl {f0(cp[l])}'),'Jellyfish':('Picks up a coin, raises it one level and drops it. Each coin can be raised once.',lambda l:f'Every {f0(je[l])} s, up to {C[int(ju[l])+1][0]}'),'Mermaid':('Tries once per fish pearl to turn it back into an egg of the same fish and version.',lambda l:f'{mch[l]*100:.0f}% chance')}
for c,t in enumerate(['Upgrade','What it does','']+[f'Level {k}' for k in range(1,9)],1): head(ug,4,c,t or None)
for i,(a,b,c_,mx) in enumerate(U):
    q=5+i*2; put(ug,q,1,a,al='left',bold=True); put(ug,q+1,1,None); put(ug,q,2,WH[a][0],al='left',wrap=True); put(ug,q+1,2,None); ug.merge_cells(start_row=q,start_column=1,end_row=q+1,end_column=1); ug.merge_cells(start_row=q,start_column=2,end_row=q+1,end_column=2); put(ug,q,3,'Price',al='left'); put(ug,q+1,3,'Effect',al='left',fill=grey)
    for l in range(1,9): put(ug,q,3+l,int(b*c_**(l-1)+1e-6) if l<=mx else None,'#,##0',color='0000FF'); put(ug,q+1,3+l,WH[a][1](l) if l<=mx else None,al='right',fill=grey,wrap=True)
    ug.row_dimensions[q].height=20; ug.row_dimensions[q+1].height=30
head(ug,31,1,'Aquarium'); head(ug,31,2,'What the back does'); head(ug,31,3,None); head(ug,31,4,'Aquarium'); head(ug,31,5,'Add a back')
bc=num(re.search(r'BACK_COST\[NTANK\] = \{([^}]*)\}',G)[1]); tk=[(a,float(b)) for a,b in re.findall(r'\{"([^"]+)",\s*([\d.e]+),\s*"[^"]*"\}',G[G.index('TANKS[]'):G.index('NTANK = 4')])]
for i,(a,b) in enumerate(tk): put(ug,32+i,1,a,al='left',bold=True); put(ug,32+i,2,'Doubles the space. Fish swim between the two sides.' if i==0 else None,al='left'); put(ug,32+i,3,None); put(ug,32+i,4,b,'#,##0;-#,##0;"Free"',color='0000FF'); put(ug,32+i,5,bc[i],'#,##0',color='0000FF')
note(ug,'A37','The Turtle, Clam, Seahorse and Snail also work in tanks you can not see. The other helpers work only in a tank you can see.',True)
note(ug,'A38','A new aquarium starts with no upgrades.',True)
for c,w in zip('ABCDEFGHIJK',(17,54,8)+(17,)*8): ug.column_dimensions[c].width=w
ug.freeze_panes='D5'; ug.row_dimensions[4].height=24
# My Changes
title(mc,'My changes','Type over any yellow cell. Changed cells turn orange, and the shaded columns update by themselves. These are the Version 1 numbers.')
note(mc,'A3','Add new fish in the empty rows. Send the file back when you are done.'); note(mc,'A4','Example request: "Make the old Tang drop two coins" or "Swap the Tetra and Goldfish prices".',True)
H2=['Fish','Price','Coin dropped','Seconds between coins','Lifespan (hours)','Length','Swim speed','Hours to earn back price','Lifetime profit','Looks and colours you want','Other requests']
for c,t in enumerate(H2,1): head(mc,6,c,t,teal if c in(8,9) else navy)
for r in range(7,25):
    i=r-7; s=S[i] if i<10 else None; vals=[s[0],s[1],C[s[2]][0],s[3],s[4],s[5],s[6]] if s else [None]*7
    for c,v in enumerate(vals,1): put(mc,r,c,v,'#,##0' if c not in(1,3) else None,color='0000FF' if c not in(1,3) else '000000',fill=yel,al='left' if c in(1,3) else 'right',bold=c==1)
    lv=f'MATCH(C{r},Rules!$B$5:$B$15,0)'; ok=f'OR(C{r}="",COUNT(B{r},D{r},E{r})<3)'
    put(mc,r,8,f'=IF({ok},"",B{r}/(INDEX({VAL},{lv})*3600/D{r}))','#,##0.0',fill=grey); put(mc,r,9,f'=IF({ok},"",{life_e(lv,f"D{r}",f"E{r}")}+B{r}*Rules!$B$31-B{r})','#,##0;-#,##0;0',fill=grey)
    for c in(10,11): put(mc,r,c,None,fill=yel,al='left',wrap=True)
    mc.row_dimensions[r].height=21
for i in range(10):
    for a,b in zip('ABCDEFG',[K[h] for h in('Fish','Price','Adult coin','Seconds between coins','Lifespan (hours)','Length','Swim speed')]): mc.conditional_formatting.add(f'{a}{7+i}',FormulaRule(formula=[f'{a}{7+i}<>Fish!${b}${5+i*3}'],fill=PatternFill('solid',bgColor='FFC27A')))
mc.conditional_formatting.add('I7:I24',FormulaRule(formula=['AND(ISNUMBER(I7),I7<0)'],font=red))
d=DataValidation(type='list',formula1='Rules!$B$5:$B$15',allow_blank=True); mc.add_data_validation(d); d.add('C7:C24'); n=DataValidation(type='decimal',operator='greaterThan',formula1='0',allow_blank=True,showErrorMessage=True,errorTitle='Numbers only',error='Please enter a number above 0. Put words in the request columns.'); mc.add_data_validation(n); n.add('B7:B24'); n.add('D7:G24')
for i,w in enumerate((18,15,20,13,12,10,10,14,17,36,44),1): mc.column_dimensions[L(i)].width=w
mc.row_dimensions[6].height=44; mc.freeze_panes='B7'
for w_ in wb: w_.page_setup.orientation='landscape'; w_.page_setup.fitToWidth=1; w_.page_setup.fitToHeight=0; w_.sheet_properties.pageSetUpPr.fitToPage=True
wb.save('Aquarium Fish 1.15.xlsx')
