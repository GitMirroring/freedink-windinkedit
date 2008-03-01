#include <pygobject.h>
 
void pywindinkedit_register_classes (PyObject *d); 
extern PyMethodDef pywindinkedit_functions[];
 
DL_EXPORT(void)
initpywindinkedit(void)
{
    PyObject *m, *d;
 
    init_pygobject ();
 
    m = Py_InitModule ("pywindinkedit", pywindinkedit_functions);
    d = PyModule_GetDict (m);
 
    pywindinkedit_register_classes (d);
 
    if (PyErr_Occurred ()) {
        Py_FatalError ("can't initialise module pywindinkedit");
    }
}
