import time

from mandelpy import mandelbrot


def main() -> None:

    start_time = time.monotonic()
    image = mandelbrot(-2.0, 1.0, -1.5, 1.5, 1024, 1024, 100)
    end_time = time.monotonic()
    duration = end_time - start_time
    print(f"Execution time: {duration:.4f} seconds")
