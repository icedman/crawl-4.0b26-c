#!python

from PIL import Image, ImageDraw

img = Image.open("assets/Scroll-o-Sprites-full.png").convert("RGBA")

OX = 32 + 2  
OY = 96 + 11 
TW = 18 
TH = 18

cropped = img.crop([OX, OY, OX + TW * 16, OY + (TH * 70)])
cropped.save("out.png")

draw = ImageDraw.Draw(img)
for y in range(0, 70):
    draw.text([20, y * TH + OY], f"{y}", fill="white")
    for x in range(0, 16):
        if (y == 0):
            draw.text([x * TW + OX, y * TH + OY - 20], f"{x}", fill="white")
        draw.rectangle([(x * TW + OX, y * TH + OY), (x * TW + TW + OX, y * TH + TH + OY)], outline="red")


img.save("out2.png")
