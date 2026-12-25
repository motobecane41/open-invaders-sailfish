from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
def font(n):return ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',n)
def assets(name):
    im=Image.new('RGB',(960,96));d=ImageDraw.Draw(im)
    for i,t in enumerate(['◀','▶','▲','▼','OK','II','+1','GO','×','↵']):
        d.text((48+i*96,46),t,font=font(31 if len(t)>1 else 42),anchor='mm',fill='white')
    im.save('pad.bmp')
    for n in (86,108,128,172):
        p=Path('icons')/f'{n}x{n}';p.mkdir(parents=True,exist_ok=True)
        im=Image.new('RGBA',(344,344));d=ImageDraw.Draw(im)
        d.rounded_rectangle((0,0,343,343),72,'#151931')
        if name=='cannonball':
            for j in range(3):d.polygon([(34,108+55*j),(280-46*j,108+55*j),(313-46*j,72+55*j),(67,72+55*j)],['#ffbf57','#fc6277','#a979ff'][j])
            d.text((172,266),'CANNONBALL',font=font(32),anchor='mm',fill='white')
        else:
            for j,row in enumerate(['1000001','0111110','1101011','1111111','0101010','1000001']):
                for i,c in enumerate(row):
                    if c=='1':d.rectangle((61+i*32,42+j*30,90+i*32,69+j*30),fill='#61faba')
            d.text((172,266),'INVADERS',font=font(42),anchor='mm',fill='white')
        im.resize((n,n),Image.Resampling.LANCZOS).save(p/(name+'.png'))
if __name__=='__main__':assets(Path.cwd().name.removesuffix('-sailfish'))
