import os ,sys
from PIL import Image

source_image = input("Enter image: ")
img = Image.open(source_image)
resize = img.resize((190, 100))
# Convert and save as BMP
resize.save("output.bmp", format="BMP")

def bmp_to_ansi(image_path):
    image = Image.open(image_path)
    
    # Convert to RGB
    image = image.convert("RGB")

    for y in range(image.height):
        for x in range(image.width):
            r, g, b = image.getpixel((x, y))
            # ANSI escape for foreground true color
            print(f"\033[38;2;{r};{g};{b}m\u2588", end="")
        print("\033[0m")  # Reset color at end of line

bmp_to_ansi("output.bmp")

if os.path.exists("output.bmp"):
    os.remove("output.bmp")
else:
    print("File not found.")

