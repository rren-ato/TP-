//Generacion de multiples rutas de arch
void emitirReportesPorCiudad(struct NodoJornada* jornadas) {
    struct NodoJornada* nj = jornadas;
    char nombArch[TAM_LINEA];
    while (nj) {
        if (esPrimeraDeSuCiudad(nj)) {
            strcpy(nombArch, PREFIJO_REPORTE);
            strcat(nombArch, nj->jornada.ciudad);
            strcat(nombArch, EXTENSION_REPORTE);
            emitirReporteCiudad(nombArch, jornadas, nj->jornada.ciudad);
        }
        nj = nj->siguiente;
    }
}

// No hace falta ant: el nodo encontrado conoce a su anterior.
bool eliminarDeLaLista(const char* codigo, struct NodoDoble*& lista) {
    struct NodoDoble* p = buscar(codigo, lista);
    if (not p) {
        return false;
    }
    if (not p->anterior) {
        lista = p->siguiente;
    } else {
        p->anterior->siguiente = p->siguiente;
    }
    if (p->siguiente) {
        p->siguiente->anterior = p->anterior;
    }
    // Liberar memoria 
    liberarParadero(p->paradero);
    delete p;
    return true;
}

// delete[] sobre nullptr no hace nada, por eso no se valida.
void liberarParadero(struct Paradero& paradero) {
    delete[] paradero.codigo;
    delete[] paradero.nombre;
    delete[] paradero.ubicacion.distrito;
}

//Buscar lista (respecto a un dia) - si fuera cadena seria con "STRCMP"
struct NodoStruct* buscarStruct(struct NodoStruct* lista, int dia) {
    struct NodoStruct* p = lista;
    while (p and p->jornada.dia != dia) {
        p = p->siguiente;
    }
    return p;
}

//INSERCION AL FINAL DE LA STRUCT
void insertarStructAlFinal(struct NodoStruct* lista, const struct Jornada& jornada) {
    struct NodoStruct* p = lista;
    struct NodoStruct* nuevo;
    nuevo = new struct NodoStruct;
    nuevo->jornada = jornada;
    nuevo->siguiente = nullptr;
    if (not lista) {
        nuevo->anterior = nullptr;
        lista = nuevo;
    } else {
        while (p->siguiente) {
            p = p->siguiente;
        }
        nuevo->anterior = p;
        p->siguiente = nuevo;
    }
}

//* Insercion o quitar algo respecto a un orden en la struct
void insertarActo(struct Jornada& jornada, int pos, const struct Acto& acto) {
    if (jornada.cantidad == MAX_ACTOS) {
        cout << "ERROR: La jornada " << jornada.dia << " esta llena" << endl;
        exit(1);
    }
    for (int i = jornada.cantidad; i > pos; i--) {
        jornada.actos[i] = jornada.actos[i - 1];
    }
    jornada.actos[pos] = acto;
    jornada.cantidad++;
}

void quitarActo(struct Jornada& jornada, int pos) {
    for (int i = pos; i < jornada.cantidad - 1; i++) {
        jornada.actos[i] = jornada.actos[i + 1];
    }
    jornada.cantidad--;
}

//Validacion de primera lectura 
bool esPrimeraDeSuCiudad(struct NodoJornada* nj) {
    struct NodoJornada* p = nj->anterior;
    while (p and strcmp(p->jornada.ciudad, nj->jornada.ciudad) != 0) {
        p = p->anterior;
    }
    return p == nullptr;
}

