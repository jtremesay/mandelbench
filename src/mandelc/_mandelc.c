#define PY_SSIZE_T_CLEAN
#include <Python.h>

static PyObject *mandelc_mandelbrot(PyObject *self, PyObject *args)
{
    double x_a;
    double x_b;
    double y_a;
    double y_b;
    int width;
    int height;
    int max_iter;

    if (!PyArg_ParseTuple(
            args,
            "ddddiii:mandelbrot",
            &x_a,
            &x_b,
            &y_a,
            &y_b,
            &width,
            &height,
            &max_iter))
    {
        return NULL;
    }

    if (width <= 1 || height <= 1)
    {
        PyErr_SetString(PyExc_ValueError, "width and height must be greater than 1");
        return NULL;
    }
    if (max_iter <= 0)
    {
        PyErr_SetString(PyExc_ValueError, "max_iter must be greater than 0");
        return NULL;
    }

    Py_ssize_t pixel_count = (Py_ssize_t)width * (Py_ssize_t)height;
    if (pixel_count <= 0 || pixel_count > PY_SSIZE_T_MAX / 3)
    {
        PyErr_SetString(PyExc_OverflowError, "image dimensions are too large");
        return NULL;
    }

    Py_ssize_t buf_len = pixel_count * 3;
    PyObject *buf = PyBytes_FromStringAndSize(NULL, buf_len);
    if (buf == NULL)
    {
        return NULL;
    }

    unsigned char *data = (unsigned char *)PyBytes_AS_STRING(buf);
    double dx = (x_b - x_a) / (double)(width - 1);
    double dy = (y_b - y_a) / (double)(height - 1);

    for (int y = 0; y < height; y++)
    {
        double cy = y * dy + y_a;
        for (int x = 0; x < width; x++)
        {
            double cx = x * dx + x_a;
            double zx = 0.0;
            double zy = 0.0;
            int i = 0;
            int escaped = 0;

            for (i = 0; i < max_iter; i++)
            {
                double zx2 = zx * zx;
                double zy2 = zy * zy;
                double zxy = zx * zy;

                zx = zx2 - zy2 + cx;
                zy = 2.0 * zxy + cy;

                if ((zx * zx + zy * zy) > 4.0)
                {
                    escaped = 1;
                    break;
                }
            }

            if (!escaped)
            {
                i = max_iter - 1;
            }

            Py_ssize_t idx = ((Py_ssize_t)y * (Py_ssize_t)width + (Py_ssize_t)x) * 3;
            data[idx + 0] = (unsigned char)((i % 4) * 64);
            data[idx + 1] = (unsigned char)((i % 8) * 32);
            data[idx + 2] = (unsigned char)((i % 16) * 16);
        }
    }

    PyObject *pil_image = PyImport_ImportModule("PIL.Image");
    if (pil_image == NULL)
    {
        Py_DECREF(buf);
        return NULL;
    }

    PyObject *frombytes = PyObject_GetAttrString(pil_image, "frombytes");
    Py_DECREF(pil_image);
    if (frombytes == NULL)
    {
        Py_DECREF(buf);
        return NULL;
    }

    PyObject *size_tuple = Py_BuildValue("(ii)", width, height);
    if (size_tuple == NULL)
    {
        Py_DECREF(frombytes);
        Py_DECREF(buf);
        return NULL;
    }

    PyObject *mode = PyUnicode_FromString("RGB");
    if (mode == NULL)
    {
        Py_DECREF(frombytes);
        Py_DECREF(size_tuple);
        Py_DECREF(buf);
        return NULL;
    }

    PyObject *image = PyObject_CallFunctionObjArgs(
        frombytes,
        mode,
        size_tuple,
        buf,
        NULL);

    Py_DECREF(mode);
    Py_DECREF(frombytes);
    Py_DECREF(size_tuple);
    Py_DECREF(buf);
    return image;
}

static PyMethodDef MandelcMethods[] = {
    {
        "mandelbrot",
        mandelc_mandelbrot,
        METH_VARARGS,
        "Render a Mandelbrot image and return a PIL.Image.Image",
    },
    {NULL, NULL, 0, NULL},
};

static struct PyModuleDef mandelcmodule = {
    PyModuleDef_HEAD_INIT,
    "_mandelc",
    "Native Mandelbrot implementation",
    -1,
    MandelcMethods,
};

PyMODINIT_FUNC PyInit__mandelc(void) { return PyModule_Create(&mandelcmodule); }
