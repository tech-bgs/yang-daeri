# 화면에 나올 글자와 코 모양을 그림으로 바꿔 words.h 를 만든다 (글꼴: Pretendard, OFL)
# flow.h 에 문장을 더하거나 고치면 다시 실행한다.
from PIL import Image,ImageDraw,ImageFont
import os
os.chdir(os.path.dirname(os.path.abspath(__file__)))
F=os.path.expanduser('~/Library/Fonts/Pretendard-%s.otf')
import re
BIG=SMALL='0123456789 .~·!?%'+''.join(re.findall(r'"([^"\n]*)"',open('flow.h').read().split('struct Goal {')[0]+open('flow.h').read().split('struct Goal {')[1]))  # flow.h 에 나오는 글자를 모두
out=['#pragma once','struct Glyph{uint16_t c;int16_t adv,w,h,dx,dy;const uint8_t*a;};','struct Font{int size,n;const Glyph*g;};']  # adv 는 1/16칸, a 는 4비트씩
def pack(im):
    b=im.tobytes();r=[]
    for y in range(im.height):
        row=[(v+8)//17 for v in b[y*im.width:(y+1)*im.width]]+[0]
        r+=[row[i]*16+row[i+1] for i in range(0,im.width,2)]
    return ','.join(map(str,r)) or '0'
def font(name,size,weight,chars):
    f=ImageFont.truetype(F%weight,size);T=[]
    for ch in sorted(set(chars)):
        im=Image.new('L',(size*2,size*2));ImageDraw.Draw(im).text((size//2,int(size*1.4)),ch,font=f,fill=255,anchor='ls');b=im.getbbox() or (0,0,0,0)
        c=im.crop(b);n='%s_%04x'%(name,ord(ch));out.append('static const uint8_t %s[]={%s};'%(n,pack(c)))
        T.append('{%d,%d,%d,%d,%d,%d,%s}'%(ord(ch),round(f.getlength(ch)*16),c.width,c.height,b[0]-size//2,b[1]-int(size*1.4),n))
    out.append('static const Glyph %s_g[]={%s};static const Font %s={%d,%d,%s_g};'%(name,','.join(T),name,size,len(T),name))
font('F104',104,'ExtraBold',BIG);font('F76',76,'ExtraBold',BIG);font('F56',56,'ExtraBold',BIG);font('F40',40,'SemiBold',SMALL);font('F44',44,'ExtraBold',BIG);font('F34',34,'Bold',BIG);font('F28',28,'SemiBold',BIG)
k=1.14*8;im=Image.new('L',(int(34*k),int(22*k)))
def bz(p,q,r,s,n=24):return[tuple((1-t)**3*p[i]+3*(1-t)**2*t*q[i]+3*(1-t)*t*t*r[i]+t**3*s[i] for i in(0,1)) for t in[j/n for j in range(n+1)]]
P=bz((200,150.5),(194,150),(184.5,141),(184.3,136))+bz((184.3,136),(184.3,131.5),(191,131.6),(200,132.4))+bz((200,132.4),(209,131.6),(215.7,131.5),(215.7,136))+bz((215.7,136),(215.5,141),(206,150),(200,150.5))
ImageDraw.Draw(im).polygon([((x-183)*k,(y-130)*k) for x,y in P],fill=255);im=im.resize((im.width//8,im.height//8),Image.LANCZOS)
out.append('static const uint8_t NOSE_a[]={%s};static const int NOSE_W=%d,NOSE_H=%d;'%(pack(im),*im.size))
open('words.h','w').write('\n'.join(out));print(os.path.getsize('words.h')//1024,'KB')
