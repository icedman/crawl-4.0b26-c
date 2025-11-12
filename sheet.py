#!python

from PIL import Image, ImageDraw

img = Image.open("assets/Scroll-o-Sprites.png").convert("RGBA")

draw = ImageDraw.Draw(img)

OX = 38 
OY = 198
TW = 16 
TH = 16
for y in range(0, TH):
    for x in range(0, TW):
        draw.rectangle([(x * TW + OX, y * TH + OY), (x * TW + TW + OX, y * TH + TH + OY)], outline="red")

img.save("out.png")
