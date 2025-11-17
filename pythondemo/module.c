#define PY_SSIZE_T_CLEAN
#include <Python.h>


double logistic(double r, double x) {
    return r * x * (1 - x);
}

double* logistic_series(double r, double x, size_t N) {
    double* s = malloc(N * sizeof(double));
    s[0] = x;
    for (size_t i = 1; i < N; ++i) {
        s[i] = logistic(r, s[i-1]);
    }
    return s;
}

char logistic_series_doc[] = "Calculate a logistic series";
static PyObject* py_logistic_series(PyObject *self, PyObject *args) {
    double r;
    double x;
    size_t N;

    if (!PyArg_ParseTuple(args, "ddn", &r, &x, &N))
        return NULL;

    double* series = logistic_series(r, x, N);

    PyObject* list = PyList_New(N);
    for (size_t i = 0; i < N; ++i) {
        PyList_SET_ITEM(list, i, PyFloat_FromDouble(series[i]));
    }
    
    return list;
}


PyMethodDef module_methods[] = {
    {
        "logistic_series",
        (PyCFunction)py_logistic_series,
        METH_VARARGS,
        logistic_series_doc
    }
};

char module_name[] = "logistic";
char module_doc[] = "Logistic function calculations";
PyModuleDef module = {
    PyModuleDef_HEAD_INIT,
    module_name,
    module_doc,
    -1,
    module_methods,
    NULL,
    NULL,
    NULL,
    NULL
};

PyMODINIT_FUNC PyInit_logistic(void) {
    return PyModule_Create(&module);
}

