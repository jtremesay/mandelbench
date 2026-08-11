from setuptools import Extension, setup

setup(
    ext_modules=[
        Extension(
            name="mandelc._mandelc",
            sources=["src/mandelc/_mandelc.c"],
        )
    ]
)
