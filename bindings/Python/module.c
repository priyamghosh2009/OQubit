#define PY_SSIZE_T_CLEAN
#include<Python.h>
#include<complex.h>
#include<stdlib.h>
#include<limits.h>
#include<oqubit.h>
#include<stdint.h>
typedef struct {
    PyObject_HEAD
    Qubit q;
} PyQubit;
typedef struct {
    PyObject_HEAD
    Qubit q;
} PyNativeQubit;
typedef struct {
    PyObject_HEAD
    Gate *gate;
} PyGate;
typedef struct {
    PyObject_HEAD
    StateVector *sv;
} PyStateVector;

static PyTypeObject PyGateType = {PyVarObject_HEAD_INIT(NULL, 0)};
static PyTypeObject PyStateVectorType = {PyVarObject_HEAD_INIT(NULL, 0)};
static PyTypeObject PyQubitType = {PyVarObject_HEAD_INIT(NULL, 0)};
static PyTypeObject PyNativeQubitType = {PyVarObject_HEAD_INIT(NULL, 0)};
static PyObject *native_qubit_from_c(Qubit *q) {
     if (q == NULL) return PyErr_NoMemory();
    PyNativeQubit *obj = PyObject_New(PyNativeQubit,&PyNativeQubitType);
    if (obj == NULL){
    qubit_free(q);
    return NULL;
    } 
    obj->q = *q;
    qubit_free(q);
    return (PyObject *)obj;
}
static PyObject *gate_wrap(Gate *gate) {
    if (gate == NULL) {
        PyErr_SetString(PyExc_RuntimeError,"Gate is not initialized.");
        return NULL;
    }
    PyGate *obj = PyObject_New(PyGate, &PyGateType);
    if (obj == NULL) return NULL;
    obj->gate = gate;
    return (PyObject *)obj;
}
#define DEFINE_GATE_FUNCTION(name, symbol) \
static PyObject *py_gate_##name(PyObject *self, PyObject *args) { \
    return gate_wrap(symbol); \
}

DEFINE_GATE_FUNCTION(ID, ID)
DEFINE_GATE_FUNCTION(H, H)
DEFINE_GATE_FUNCTION(X, X)
DEFINE_GATE_FUNCTION(Y, Y)
DEFINE_GATE_FUNCTION(Z, Z)
DEFINE_GATE_FUNCTION(CNOT, CNOT)
DEFINE_GATE_FUNCTION(CY, CY)
DEFINE_GATE_FUNCTION(CZ, CZ)
DEFINE_GATE_FUNCTION(CH, CH)
DEFINE_GATE_FUNCTION(SWAP, SWAP)
DEFINE_GATE_FUNCTION(TOFFOLI, TOFFOLI)
DEFINE_GATE_FUNCTION(CSWAP, CSWAP)
static PyObject *py_gate_apply(PyObject *self, PyObject *args) {
    PyGate *gate;
    PyQubit *qubit;
    if (!PyArg_ParseTuple(args, "O!O!",&PyGateType, &gate,&PyQubitType, &qubit)) return NULL;
    Qubit *result = apply_single_gate( gate->gate, &qubit->q);
    if (result == NULL) return PyErr_NoMemory();
    PyQubit *wrapped = PyObject_New(PyQubit,&PyQubitType);
    if (wrapped == NULL) {
        qubit_free(result);
        return NULL;
    }
    ((PyQubit *)wrapped)->q = *result;
    qubit_free(result);
    return (PyObject *)wrapped;
}
static int py_indices_from_sequence(PyObject *sequence,size_t num_qubits,size_t **indices,size_t *count,const char *name){
    *indices = NULL;
    *count = 0;
    if (sequence == Py_None) return 1;
    PyObject *fast = PySequence_Fast(sequence,"Expected a sequence of qubit indices.");
    if (!fast) return 0;
    Py_ssize_t n = PySequence_Fast_GET_SIZE(fast);
    if (n > 0) {
        *indices = malloc((size_t)n * sizeof(size_t));
        if (!*indices) {
            Py_DECREF(fast);
            PyErr_NoMemory();
            return 0;
        }
    }
    for (Py_ssize_t i = 0; i < n; i++) {
        PyObject *item = PySequence_Fast_GET_ITEM(fast, i);
        if (!PyLong_Check(item)) {
            PyErr_Format(PyExc_TypeError,"%s indices must be integers.",name);
            goto error;
        }
        size_t index = PyLong_AsSize_t(item);
        if (PyErr_Occurred())
            goto error;
        if (index >= num_qubits) {
            PyErr_Format(PyExc_IndexError,"%s index %zu is outside the StateVector.",name,index);
            goto error;
        }
        for (Py_ssize_t j = 0; j < i; j++) {
            if ((*indices)[j] == index) {
                PyErr_Format(PyExc_ValueError,"Duplicate %s index: %zu.",name,index);
                goto error;
            }
        }
        (*indices)[i] = index;
    }
    *count = (size_t)n;
    Py_DECREF(fast);
    return 1;
error:
    free(*indices);
    *indices = NULL;
    Py_DECREF(fast);
    return 0;
}
static PyObject *py_gate_apply_sv(PyObject *self,PyObject *args,PyObject *kwargs){
    PyGate *gate;
    PyStateVector *sv;
    PyObject *controls_obj = Py_None;
    PyObject *targets_obj = Py_None;
    static char *kwlist[] = {
        "gate",
        "sv",
        "controls",
        "targets",
        NULL
    };
    if (!PyArg_ParseTupleAndKeywords(args,kwargs,"O!O!|OO",kwlist,&PyGateType,&gate,&PyStateVectorType,&sv,&controls_obj,&targets_obj)){
        return NULL;
    }
    if (!gate->gate || !sv->sv) {
        PyErr_SetString(PyExc_RuntimeError,"Invalid Gate or StateVector.");
        return NULL;
    }
    if (targets_obj == Py_None) {
        PyErr_SetString(PyExc_TypeError,"targets must be provided.");
        return NULL;
    }
    size_t *control_indices = NULL;
    size_t *target_indices = NULL;
    size_t num_controls = 0;
    size_t num_targets = 0;
    if (!py_indices_from_sequence(controls_obj,sv->sv->num_qubits,&control_indices,&num_controls,"Control")){
        return NULL;
    }
    if (!py_indices_from_sequence(targets_obj,sv->sv->num_qubits,&target_indices,&num_targets,"Target")){
        free(control_indices);
        return NULL;
    }
     if (num_controls != gate->gate->num_controls ||num_targets != gate->gate->num_targets) {
        PyErr_Format(PyExc_ValueError,"Gate %s requires %zu controls and %zu targets.",gate->gate->name,gate->gate->num_controls,gate->gate->num_targets);
        goto error;
    }
    for (size_t i = 0; i < num_controls; i++) {
        for (size_t j = 0; j < num_targets; j++) {
            if (control_indices[i] == target_indices[j]) {
                PyErr_SetString(PyExc_ValueError,"Control and target indices cannot overlap.");
                goto error;
            }
        }
    }
    size_t size_bits = sizeof(size_t) * CHAR_BIT;
    if (num_targets >= size_bits ||num_controls >= size_bits ||num_controls > (size_bits - 1) - num_targets) {
        PyErr_SetString(PyExc_OverflowError,"Gate dimension exceeds supported size.");
        goto error;
    }
    size_t local_qubits = num_controls + num_targets;
    size_t local_dimension = (size_t)1 << local_qubits;
    if (!gate->gate->m ||gate->gate->m->rows != local_dimension ||gate->gate->m->cols != local_dimension) {
        PyErr_SetString(PyExc_ValueError,"Gate matrix dimensions do not match its arity.");
        goto error;
    }
    QubitIndices controls = {
        num_controls,
        control_indices
    };
    QubitIndices targets = {
        num_targets,
        target_indices
    };
   StateVector *old_sv = sv->sv;
    StateVector *result = apply_multi_gates(gate->gate,old_sv,controls,targets);
    free(control_indices);
    free(target_indices);
    if (!result) {
        PyErr_SetString(PyExc_RuntimeError,"Native gate application failed.");
        return NULL;
    }
    sv->sv = result;
    statevector_free(old_sv);
    Py_INCREF(sv);
    return (PyObject *)sv;
error:
    free(control_indices);
    free(target_indices);
    return NULL;
}
static PyMethodDef gate_methods[] = {
    {"ID", py_gate_ID, METH_NOARGS, "Identity gate."},
    {"H", py_gate_H, METH_NOARGS, "Hadamard gate."},
    {"X", py_gate_X, METH_NOARGS, "Pauli-X gate."},
    {"Y", py_gate_Y, METH_NOARGS, "Pauli-Y gate."},
    {"Z", py_gate_Z, METH_NOARGS, "Pauli-Z gate."},
    {"CNOT", py_gate_CNOT, METH_NOARGS, "Controlled NOT gate."},
    {"CY", py_gate_CY, METH_NOARGS, "Controlled Y gate."},
    {"CZ", py_gate_CZ, METH_NOARGS, "Controlled Z gate."},
    {"CH", py_gate_CH, METH_NOARGS, "Controlled Hadamard gate."},
    {"SWAP", py_gate_SWAP, METH_NOARGS, "SWAP gate."},
    {"TOFFOLI", py_gate_TOFFOLI, METH_NOARGS, "Toffoli gate."},
    {"CSWAP", py_gate_CSWAP, METH_NOARGS, "Controlled SWAP gate."},
    {"apply", py_gate_apply, METH_VARARGS, "Apply a single-qubit gate."},
    {"apply_sv",(PyCFunction)py_gate_apply_sv,METH_VARARGS | METH_KEYWORDS,"Apply a quantum gate to a StateVector."},
    {NULL, NULL, 0, NULL}
};
static PyObject *py_prob_q0(PyObject *self, PyObject *args) {
    PyQubit *q;
    if (!PyArg_ParseTuple(args, "O!", &PyQubitType, &q)) return NULL;
    double p = prob_q0(&q->q);
    return PyFloat_FromDouble(p);
}
static PyObject *py_prob_q1(PyObject *self, PyObject *args) {
    PyQubit *q;
    if (!PyArg_ParseTuple(args, "O!", &PyQubitType, &q)) return NULL;
    double p = prob_q1(&q->q);
    return PyFloat_FromDouble(p);
}
static PyObject *py_prob_sv(PyObject *self, PyObject *args) {
    const char *basis;
    PyStateVector *sv;
    if (!PyArg_ParseTuple(args, "sO!",&basis,&PyStateVectorType,&sv)) return NULL;
    double p = prob_sv(basis, sv->sv);
    return PyFloat_FromDouble(p);
}
static PyMethodDef probability_methods[] = {
    {"prob_q0", py_prob_q0, METH_VARARGS,
     "Probability of qubit being in |0>."},
    {"prob_q1", py_prob_q1, METH_VARARGS,
     "Probability of qubit being in |1>."},
    {"prob_sv", py_prob_sv, METH_VARARGS,
     "Probability of a statevector basis state."},
    {NULL, NULL, 0, NULL}
};
static PyObject *py_zero(PyObject *self, PyObject *args) {
    return native_qubit_from_c(zero());
}
static PyObject *py_one(PyObject *self, PyObject *args) {
    return native_qubit_from_c(one());
}

static PyObject *py_plus(PyObject *self, PyObject *args) {
    return native_qubit_from_c(plus());
}

static PyObject *py_minus(PyObject *self, PyObject *args) {
    return native_qubit_from_c(minus());
}

static PyObject *py_plus_i(PyObject *self, PyObject *args) {
    return native_qubit_from_c(plus_i());
}

static PyObject *py_minus_i(PyObject *self, PyObject *args) {
    return native_qubit_from_c(minus_i());
}
static PyObject *py_measure_qubit(PyObject *self, PyObject *args){
    PyObject *obj;
    if (!PyArg_ParseTuple(args, "O", &obj))
        return NULL;
    Qubit *q = NULL;
    if (PyObject_TypeCheck(obj, &PyQubitType)) {
        q = &((PyQubit *)obj)->q;
    }
    else if (PyObject_TypeCheck(obj, &PyNativeQubitType)) {
        q = &((PyNativeQubit *)obj)->q;
    }
    else {
        PyErr_SetString(PyExc_TypeError,"Expected an OQubit Qubit or NativeQubit.");
        return NULL;
    }
    int result = measure_qubit(q);
    if (result < 0) {
        PyErr_SetString(PyExc_RuntimeError,"Native qubit measurement failed.");
        return NULL;
    }
    return PyLong_FromLong(result);
}
static PyObject *oq_create(PyObject *self, PyObject *args) {
    PyQubit *result = PyObject_New(PyQubit,&PyQubitType);
    if (result == NULL)
        return NULL;
    Py_ssize_t argc = PyTuple_GET_SIZE(args);
    if (argc == 1) {
        PyObject *arg = PyTuple_GET_ITEM(args, 0);
        if (!PyObject_TypeCheck(arg, &PyNativeQubitType)) {
            Py_DECREF(result);
            PyErr_SetString(PyExc_TypeError,"Expected a NativeQubit or two complex amplitudes");
            return NULL;
        }
        PyNativeQubit *native = (PyNativeQubit *)arg;
        result->q = native->q;
        return (PyObject *)result;
    }
    if (argc == 2) {
        PyObject *alpha_obj = PyTuple_GET_ITEM(args, 0);
        PyObject *beta_obj = PyTuple_GET_ITEM(args, 1);
        Py_complex alpha = PyComplex_AsCComplex(alpha_obj);
        if (PyErr_Occurred()) {
            Py_DECREF(result);
            return NULL;
        }
        Py_complex beta = PyComplex_AsCComplex(beta_obj);
        if (PyErr_Occurred()) {
            Py_DECREF(result);
            return NULL;
        }
        result->q.alpha = alpha.real + alpha.imag * I;
        result->q.beta = beta.real + beta.imag * I;
        return (PyObject *)result;
    }
    Py_DECREF(result);
    PyErr_SetString(PyExc_TypeError,"create() takes either one NativeQubit or two amplitudes");
    return NULL;
}
static PyObject *py_statevector_create(PyObject *self,PyObject *args){
    Py_ssize_t n = PyTuple_Size(args);
    if (n <= 0) {
        PyErr_SetString(PyExc_ValueError,"At least one qubit is required.");
        return NULL;
    }
    Qubit **qubits = malloc((size_t)n * sizeof(Qubit *));
    if (!qubits) return PyErr_NoMemory();
    for (Py_ssize_t i = 0; i < n; i++) {
        PyObject *obj = PyTuple_GetItem(args, i);
        if (!PyObject_TypeCheck(obj, &PyQubitType)) {
            free(qubits);
            PyErr_SetString(PyExc_TypeError,"All arguments must be OQubit Qubit objects.");
            return NULL;
        }
        PyQubit *q = (PyQubit *)obj;
        qubits[i] = &q->q;
    }
    StateVector *sv = statevector_create_array((size_t)n,qubits);
    free(qubits);
    if (!sv) {
        PyErr_SetString(PyExc_ValueError,"Failed to create StateVector. Check qubit normalization and inputs.");
        return NULL;
    }
    PyStateVector *result = PyObject_New(PyStateVector,&PyStateVectorType);
    if (!result) {
        statevector_free(sv);
        return NULL;
    }
    result->sv = sv;
    return (PyObject *)result;
}
static PyObject *py_apply_algorithm(PyObject *self, PyObject *args) {
    int algo;
    if (!PyArg_ParseTuple(args, "i", &algo))
        return NULL;
    if (algo < ALGORITHM_BELL_STATE ||algo > ALGORITHM_DEUTSCH_JOZSA) {
        PyErr_SetString(PyExc_ValueError, "Invalid algorithm type.");
        return NULL;
    }
    StateVector *sv = apply_algorithm((ALGORITHM_TYPE)algo);
    if (!sv) {
        PyErr_SetString(PyExc_RuntimeError, "Algorithm execution failed.");
        return NULL;
    }
    PyStateVector *result = PyObject_New(PyStateVector,&PyStateVectorType);
    if (!result) {
        statevector_free(sv);
        return NULL;
    }
    result->sv = sv;
    return (PyObject *)result;
}
static PyObject *py_statevector_print(PyStateVector *self,PyObject *Py_UNUSED(ignored)){
    statevector_print(self->sv);
    Py_RETURN_NONE;
}
static PyObject *py_statevector_num_qubits(PyStateVector *self,void *closure){
    return PyLong_FromSize_t(self->sv->num_qubits);
}
static PyObject *py_statevector_dimension(PyStateVector *self,void *closure){
    return PyLong_FromSize_t(self->sv->dimension);
}
static PyObject *py_statevector_measure(PyStateVector *self,PyObject *args){
    Py_ssize_t qubit;
    if (!PyArg_ParseTuple(args, "n", &qubit))
        return NULL;
    if (self->sv == NULL) {
        PyErr_SetString(PyExc_RuntimeError,"Invalid StateVector.");
        return NULL;
    }
    if (qubit < 0 || (size_t)qubit >= self->sv->num_qubits) {
        PyErr_SetString(PyExc_IndexError,"Qubit index is outside the StateVector.");
        return NULL;
    }
    int result = measure_statevector(self->sv,(size_t)qubit);
    if (result < 0) {
        PyErr_SetString(PyExc_RuntimeError,"StateVector measurement failed.");
        return NULL;
    }
    return PyLong_FromLong(result);
}
static PyObject *py_statevector_measure_all(PyStateVector *self,PyObject *Py_UNUSED(ignored)){
    if (self->sv == NULL) {
        PyErr_SetString(PyExc_RuntimeError,"Invalid StateVector.");
        return NULL;
    }
    size_t count = self->sv->num_qubits;
    if (count > (size_t)PY_SSIZE_T_MAX ||
        count > SIZE_MAX / sizeof(int)) {
        PyErr_SetString(PyExc_OverflowError,"Too many qubits to measure.");
        return NULL;
    }
    int *results = PyMem_Malloc(count * sizeof(int));
    if (results == NULL && count != 0)
        return PyErr_NoMemory();
    if (!measure_all(self->sv, results, count)) {
        PyMem_Free(results);
        PyErr_SetString(PyExc_RuntimeError,"Native StateVector measurement failed.");
        return NULL;
    }
    PyObject *list = PyList_New((Py_ssize_t)count);
    if (list == NULL) {
        PyMem_Free(results);
        return NULL;
    }
    for (size_t i = 0; i < count; i++) {
        PyObject *value = PyLong_FromLong(results[i]);
        if (value == NULL) {
            PyMem_Free(results);
            Py_DECREF(list);
            return NULL;
        }
        PyList_SET_ITEM(list, (Py_ssize_t)i, value);
    }
    PyMem_Free(results);
    return list;
}
static PyMethodDef statevector_methods[] = {{"print",(PyCFunction)py_statevector_print,METH_NOARGS,"Print the statevector."},{"measure",(PyCFunction)py_statevector_measure,METH_VARARGS,"Measure a selected qubit."},{"measure_all",(PyCFunction)py_statevector_measure_all,METH_NOARGS,"Measure all qubits."},{NULL, NULL, 0, NULL}};
static PyGetSetDef statevector_getset[] = {{"num_qubits",(getter)py_statevector_num_qubits,NULL,"Number of qubits.",NULL},{"dimension",(getter)py_statevector_dimension,NULL,"Statevector dimension.",NULL},{NULL, NULL, NULL, NULL, NULL}};
static PyMethodDef statevector_module_methods[] = {{"create",py_statevector_create,METH_VARARGS,"Create a StateVector from Qubit objects."},{NULL, NULL, 0, NULL}};
static PyObject *oq_get_alpha(PyQubit *self, void *closure) {
    return PyComplex_FromDoubles(creal(self->q.alpha), cimag(self->q.alpha));
}
static PyObject *oq_get_beta(PyQubit *self, void *closure) {
    return PyComplex_FromDoubles(creal(self->q.beta), cimag(self->q.beta));
}
static PyObject *oq_qubit_normalize(PyQubit *self, PyObject *args) {
    if (qubit_normalize(&self->q)) {Py_RETURN_TRUE;}
    Py_RETURN_FALSE;
}
static PyObject *oq_qubit_is_normalized(PyQubit *self, PyObject *args) {
    if (qubit_is_normalized(&self->q)) {
        Py_RETURN_TRUE;
    }
    Py_RETURN_FALSE;
}
static PyObject *oq_version(PyObject *self, PyObject *args){
    return PyUnicode_FromString("0.3.0");
}
static PyMethodDef oq_qubit_instance_methods[] = {{"normalize",(PyCFunction)oq_qubit_normalize,METH_NOARGS,"Normalize the qubit."},{"is_normalized",(PyCFunction)oq_qubit_is_normalized,METH_NOARGS,"Check whether the qubit is normalized."},{NULL, NULL, 0, NULL}};
static PyGetSetDef oq_qubit_getset[] = {{"alpha", (getter)oq_get_alpha, NULL, "Qubit alpha amplitude", NULL},{"beta", (getter)oq_get_beta, NULL, "Qubit beta amplitude", NULL},{NULL, NULL, NULL, NULL, NULL}};
static PyMethodDef oq_methods[] = {{"version",oq_version,METH_NOARGS,"Return the OQubit version."},{"create", oq_create, METH_VARARGS, "Create a Python Qubit."},{"measure",py_measure_qubit,METH_VARARGS,"Measure a single qubit."},{NULL, NULL, 0, NULL}};
static PyMethodDef oq_qubit_methods[] = {{"zero", py_zero, METH_NOARGS, "Return zero state."},{"one", py_one, METH_NOARGS, "Return one state."},{"plus", py_plus, METH_NOARGS, "Return plus state."},{"minus", py_minus, METH_NOARGS, "Return minus state."},{"plus_i", py_plus_i, METH_NOARGS, "Return plus i state."},{"minus_i", py_minus_i, METH_NOARGS, "Return minus i state."},{NULL, NULL, 0, NULL}};
static PyMethodDef algorithms_methods[] = {{"apply",py_apply_algorithm,METH_VARARGS,"Execute a quantum algorithm."},{NULL, NULL, 0, NULL}};
static struct PyModuleDef oq_qubit_module = {
    PyModuleDef_HEAD_INIT,
    "oqubit.qubit",
    "OQubit predefined qubit states",
    -1,
    oq_qubit_methods
};
static struct PyModuleDef oq_module = {
    PyModuleDef_HEAD_INIT,
    "oqubit",
    "OQubit Python bindings",
    -1,
    oq_methods
};
static struct PyModuleDef gate_module = {
    PyModuleDef_HEAD_INIT,
    "oqubit.gates",
    "OQubit quantum gates",
    -1,
    gate_methods
};
static struct PyModuleDef probability_module = {
    PyModuleDef_HEAD_INIT,
    "oqubit.probability",
    "OQubit probability calculations",
    -1,
    probability_methods
};
static struct PyModuleDef statevector_module = {
    PyModuleDef_HEAD_INIT,
    "oqubit.statevector",
    "OQubit StateVector module",
    -1,
    statevector_module_methods
};
static struct PyModuleDef algorithms_module = {
    PyModuleDef_HEAD_INIT,
    "oqubit.algorithms",
    "OQubit quantum algorithms",
    -1,
    algorithms_methods
};
static void gate_dealloc(PyGate *self) {
    Py_TYPE(self)->tp_free((PyObject *)self);
}
static void statevector_dealloc(PyStateVector *self) {
    if (self->sv != NULL) {
        statevector_free(self->sv);
        self->sv = NULL;
    }
    Py_TYPE(self)->tp_free((PyObject *)self);
}

PyMODINIT_FUNC PyInit_oqubit(void) {
    srand((unsigned int)time(NULL));
    if (!gates_init()){
        PyErr_SetString(PyExc_RuntimeError,"Failed to initialize OQubit gates.");
        return NULL;
    }
    PyQubitType.tp_name = "oqubit.Qubit";
    PyQubitType.tp_basicsize = sizeof(PyQubit);
    PyQubitType.tp_flags = Py_TPFLAGS_DEFAULT;
    PyQubitType.tp_getset = oq_qubit_getset;
    PyNativeQubitType.tp_name = "oqubit._NativeQubit";
    PyNativeQubitType.tp_basicsize = sizeof(PyNativeQubit);
    PyNativeQubitType.tp_flags = Py_TPFLAGS_DEFAULT;
    PyQubitType.tp_methods = oq_qubit_instance_methods;
    PyGateType.tp_name = "oqubit.Gate";
    PyGateType.tp_basicsize = sizeof(PyGate);
    PyGateType.tp_dealloc = (destructor)gate_dealloc;
    PyGateType.tp_flags = Py_TPFLAGS_DEFAULT;
   PyStateVectorType.tp_name = "oqubit.statevector.StateVector";
PyStateVectorType.tp_basicsize = sizeof(PyStateVector);
PyStateVectorType.tp_flags = Py_TPFLAGS_DEFAULT;
PyStateVectorType.tp_dealloc = (destructor)statevector_dealloc;
PyStateVectorType.tp_methods = statevector_methods;
PyStateVectorType.tp_getset = statevector_getset;
if (PyType_Ready(&PyStateVectorType) < 0)
    return NULL;
    if (PyType_Ready(&PyGateType) < 0)
    return NULL;
    if (PyType_Ready(&PyQubitType) < 0)
        return NULL;
    if (PyType_Ready(&PyNativeQubitType) < 0)
        return NULL;
    PyObject *m = PyModule_Create(&oq_module);
    if (m == NULL)
        return NULL;
    Py_INCREF(&PyQubitType);
    if (PyModule_AddObject(m,"Qubit",(PyObject *)&PyQubitType) < 0) {
        Py_DECREF(&PyQubitType);
        Py_DECREF(m);
        return NULL;
    }
    PyObject *qm = PyModule_Create(&oq_qubit_module);
    if (qm == NULL) {
        Py_DECREF(m);
        return NULL;
    }
    if (PyDict_SetItemString(PyImport_GetModuleDict(),"oqubit.qubit",qm) < 0) {
        Py_DECREF(qm);
        Py_DECREF(m);
        return NULL;
    }
    if (PyModule_AddObject(m, "qubit", qm) < 0) {
        Py_DECREF(qm);
        Py_DECREF(m);
        return NULL;
    }
    PyObject *gm = PyModule_Create(&gate_module);
if (gm == NULL) {
    Py_DECREF(m);
    return NULL;
}
if (PyDict_SetItemString(PyImport_GetModuleDict(),"oqubit.gates",gm) < 0) {
    Py_DECREF(gm);
    Py_DECREF(m);
    return NULL;
}
if (PyModule_AddObject(m, "gates", gm) < 0) {
    Py_DECREF(gm);
    Py_DECREF(m);
    return NULL;
}
PyObject *prob_module = PyModule_Create(&probability_module);
if (prob_module == NULL) {
    Py_DECREF(m);
    return NULL;
}
if (PyDict_SetItemString(PyImport_GetModuleDict(),"oqubit.probability",prob_module) < 0) {
    Py_DECREF(prob_module);
    Py_DECREF(m);
    return NULL;
}
if (PyModule_AddObject(m, "probability", prob_module) < 0) {
    Py_DECREF(prob_module);
    Py_DECREF(m);
    return NULL;
}
PyObject *sv_module = PyModule_Create(&statevector_module);

if (!sv_module) {
    Py_DECREF(m);
    return NULL;
}

if (PyDict_SetItemString(PyImport_GetModuleDict(),"oqubit.statevector",sv_module) < 0) {
    Py_DECREF(sv_module);
    Py_DECREF(m);
    return NULL;
}
if (PyModule_AddObject(m, "statevector", sv_module) < 0) {
    Py_DECREF(sv_module);
    Py_DECREF(m);
    return NULL;
}
if (PyModule_AddObject(m, "statevector", sv_module) < 0) {
    Py_DECREF(sv_module);
    Py_DECREF(m);
    return NULL;
}
PyObject *am = PyModule_Create(&algorithms_module);
if (am == NULL) {
    Py_DECREF(m);
    return NULL;
}
if (PyDict_SetItemString(PyImport_GetModuleDict(),"oqubit.algorithms",am) < 0) {
    Py_DECREF(am);
    Py_DECREF(m);
    return NULL;
}
if (PyModule_AddIntConstant(am, "BELL_STATE",ALGORITHM_BELL_STATE) < 0 ||PyModule_AddIntConstant(am, "DEUTSCH",ALGORITHM_DEUTSCH) < 0 ||PyModule_AddIntConstant(am, "BERNSTEIN_VAZIRANI",ALGORITHM_BERNSTEIN_VAZIRANI) < 0 ||PyModule_AddIntConstant(am, "DEUTSCH_JOZSA",ALGORITHM_DEUTSCH_JOZSA) < 0) {
    Py_DECREF(am);
    Py_DECREF(m);
    return NULL;
}
if (PyModule_AddObject(m, "algorithms", am) < 0) {
    Py_DECREF(am);
    Py_DECREF(m);
    return NULL;
}
    return m;
}