import argparse
import time
from collections.abc import Callable

from PIL import Image

from mandelpy import mandelbrot as mandelbrot_py

MandelbrotFunc = Callable[[float, float, float, float, int, int, int], Image.Image]


def _run_once(name: str, func: MandelbrotFunc, args: argparse.Namespace) -> float:
    start_time = time.monotonic()
    _ = func(
        args.x_a,
        args.x_b,
        args.y_a,
        args.y_b,
        args.width,
        args.height,
        args.max_iter,
    )
    duration = time.monotonic() - start_time
    print(f"{name:>8}: {duration:.4f} seconds")
    return duration


def _build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description="Benchmark Mandelbrot implementations")
    parser.add_argument("--backend", choices=("py", "c", "both"), default="both")
    parser.add_argument("--x-a", type=float, default=-2.0)
    parser.add_argument("--x-b", type=float, default=1.0)
    parser.add_argument("--y-a", type=float, default=-1.5)
    parser.add_argument("--y-b", type=float, default=1.5)
    parser.add_argument("--width", type=int, default=1024)
    parser.add_argument("--height", type=int, default=1024)
    parser.add_argument("--max-iter", type=int, default=100)
    return parser


def main() -> None:
    parser = _build_parser()
    args = parser.parse_args()

    py_time: float | None = None
    c_time: float | None = None

    if args.backend in ("py", "both"):
        py_time = _run_once("mandelpy", mandelbrot_py, args)

    if args.backend in ("c", "both"):
        try:
            from mandelc import mandelbrot as mandelbrot_c
        except ImportError:
            if args.backend == "c":
                print("mandelc backend unavailable: native extension not built")
                raise SystemExit(1)
            print(" mandelc: unavailable (native extension not built)")
        else:
            c_time = _run_once("mandelc", mandelbrot_c, args)

    if py_time is not None and c_time is not None:
        print(f" speedup: {py_time / c_time:.2f}x")
