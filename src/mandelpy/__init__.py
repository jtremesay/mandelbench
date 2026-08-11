from PIL import Image


def mandelbrot(
    x_a: float,
    x_b: float,
    y_a: float,
    y_b: float,
    width: int,
    height: int,
    max_iter: int,
) -> Image.Image:
    image = Image.new("RGB", (width, height))

    for y in range(height):
        for x in range(width):
            zx = x * (x_b - x_a) / (width - 1) + x_a
            zy = y * (y_b - y_a) / (height - 1) + y_a
            c = complex(zx, zy)
            z = 0.0j
            for i in range(max_iter):
                z = z * z + c
                if abs(z) > 2.0:
                    break
            color = (i % 4 * 64, i % 8 * 32, i % 16 * 16)
            image.putpixel((x, y), color)

    return image
