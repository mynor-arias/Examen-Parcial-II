#include <iostream>
#include <string>
using namespace std;

// nodo simple
struct Nodo {
    int valor;
    Nodo *next;
};

// nodo doble para historial
struct NodoD {
    int valor;
    string estructura;
    int orden;
    NodoD *prev;
    NodoD *next;
};

// nodo arbol
struct NodoA {
    int valor;
    NodoA *izq;
    NodoA *der;
};

// pila
Nodo *top = NULL;

// cola
Nodo *front = NULL;
Nodo *rear = NULL;

// lista negativos
Nodo *head = NULL;

// historial
NodoD *headHist = NULL;
NodoD *tailHist = NULL;

// arbol
NodoA *root = NULL;

// contadores
int pares = 0;
int impares = 0;
int negativos = 0;
int ceros = 0;
int orden = 0;
int mayor = 0;
int menor = 0;
bool primero = true;

// pila
void insertarPila(int v) {
    Nodo *nuevo = new Nodo;
    nuevo->valor = v;
    nuevo->next = top;
    top = nuevo;
}

void mostrarPila() {
    if (top == NULL) {
        cout << "pila vacia" << endl;
        return;
    }
    Nodo *aux = top;
    while (aux != NULL) {
        cout << aux->valor << " ";
        aux = aux->next;
    }
    cout << endl;
}

// cola
void insertarCola(int v) {
    Nodo *nuevo = new Nodo;
    nuevo->valor = v;
    nuevo->next = NULL;
    if (front == NULL) {
        front = nuevo;
        rear = nuevo;
    } else {
        rear->next = nuevo;
        rear = nuevo;
    }
}

void mostrarCola() {
    if (front == NULL) {
        cout << "cola vacia" << endl;
        return;
    }
    Nodo *aux = front;
    while (aux != NULL) {
        cout << aux->valor << " ";
        aux = aux->next;
    }
    cout << endl;
}

// lista simple negativos
void insertarLista(int v) {
    Nodo *nuevo = new Nodo;
    nuevo->valor = v;
    nuevo->next = NULL;
    if (head == NULL) {
        head = nuevo;
    } else {
        Nodo *aux = head;
        while (aux->next != NULL) {
            aux = aux->next;
        }
        aux->next = nuevo;
    }
}

void mostrarLista() {
    if (head == NULL) {
        cout << "lista vacia" << endl;
        return;
    }
    Nodo *aux = head;
    while (aux != NULL) {
        cout << aux->valor << " ";
        aux = aux->next;
    }
    cout << endl;
}

// elimina los que tienen magnitud menor a 10
int eliminarNegativos() {
    int contador = 0;
    Nodo *actual = head;
    Nodo *anterior = NULL;
    while (actual != NULL) {
        if (-actual->valor < 10) {
            Nodo *borrar = actual;
            if (anterior == NULL) {
                head = actual->next;
                actual = head;
            } else {
                anterior->next = actual->next;
                actual = actual->next;
            }
            delete borrar;
            contador++;
        } else {
            anterior = actual;
            actual = actual->next;
        }
    }
    return contador;
}

// historial lista doble
void insertarHist(int v, string e) {
    NodoD *nuevo = new NodoD;
    orden++;
    nuevo->valor = v;
    nuevo->estructura = e;
    nuevo->orden = orden;
    nuevo->prev = tailHist;
    nuevo->next = NULL;
    if (headHist == NULL) {
        headHist = nuevo;
        tailHist = nuevo;
    } else {
        tailHist->next = nuevo;
        tailHist = nuevo;
    }
}

void mostrarHist() {
    if (headHist == NULL) {
        cout << "historial vacio" << endl;
        return;
    }
    cout << "adelante:" << endl;
    NodoD *aux = headHist;
    while (aux != NULL) {
        cout << aux->orden << " - " << aux->valor << " - " << aux->estructura << endl;
        aux = aux->next;
    }
    cout << "atras:" << endl;
    aux = tailHist;
    while (aux != NULL) {
        cout << aux->orden << " - " << aux->valor << " - " << aux->estructura << endl;
        aux = aux->prev;
    }
}

// arbol bst
NodoA* insertarArbol(NodoA *n, int v) {
    if (n == NULL) {
        NodoA *nuevo = new NodoA;
        nuevo->valor = v;
        nuevo->izq = NULL;
        nuevo->der = NULL;
        return nuevo;
    }
    if (v < n->valor) {
        n->izq = insertarArbol(n->izq, v);
    } else if (v > n->valor) {
        n->der = insertarArbol(n->der, v);
    }
    return n;
}

void inorden(NodoA *n) {
    if (n == NULL) return;
    inorden(n->izq);
    cout << n->valor << " ";
    inorden(n->der);
}

void preorden(NodoA *n) {
    if (n == NULL) return;
    cout << n->valor << " ";
    preorden(n->izq);
    preorden(n->der);
}

void postorden(NodoA *n) {
    if (n == NULL) return;
    postorden(n->izq);
    postorden(n->der);
    cout << n->valor << " ";
}

NodoA* buscar(NodoA *n, int v) {
    if (n == NULL) return NULL;
    if (n->valor == v) return n;
    if (v < n->valor) return buscar(n->izq, v);
    return buscar(n->der, v);
}

void liberarArbol(NodoA *n) {
    if (n == NULL) return;
    liberarArbol(n->izq);
    liberarArbol(n->der);
    delete n;
}

// construye el bst con los positivos de pila y cola
void construirBST() {
    if (root != NULL) {
        liberarArbol(root);
        root = NULL;
    }
    int total = 0;
    Nodo *aux = top;
    while (aux != NULL) {
        root = insertarArbol(root, aux->valor);
        total++;
        aux = aux->next;
    }
    aux = front;
    while (aux != NULL) {
        root = insertarArbol(root, aux->valor);
        total++;
        aux = aux->next;
    }
    if (total == 0) {
        cout << "no hay positivos para el arbol" << endl;
        return;
    }
    cout << "arbol construido con " << total << " valores" << endl;
    cout << "inorden: ";
    inorden(root);
    cout << endl;
    cout << "preorden: ";
    preorden(root);
    cout << endl;
    cout << "postorden: ";
    postorden(root);
    cout << endl;
}

// ingreso de n numeros
void ingresar() {
    int n;
    cout << "cuantos numeros? ";
    cin >> n;
    while (n <= 0) {
        cout << "tiene que ser mayor a 0: ";
        cin >> n;
    }
    for (int i = 0; i < n; i++) {
        int v;
        cout << "numero " << (i+1) << ": ";
        cin >> v;

        if (v == 0) {
            ceros++;
            cout << "cero rechazado" << endl;
            continue;
        }

        // mayor y menor
        if (primero == true) {
            mayor = v;
            menor = v;
            primero = false;
        } else {
            if (v > mayor) mayor = v;
            if (v < menor) menor = v;
        }

        // clasificar
        if (v < 0) {
            insertarLista(v);
            insertarHist(v, "LISTA");
            negativos++;
        } else if (v % 2 == 0) {
            insertarCola(v);
            insertarHist(v, "COLA");
            pares++;
        } else {
            insertarPila(v);
            insertarHist(v, "PILA");
            impares++;
        }
    }
}

void estadisticas() {
    int total = pares + impares + negativos;
    cout << "pares positivos: " << pares << endl;
    cout << "impares positivos: " << impares << endl;
    cout << "negativos: " << negativos << endl;
    cout << "ceros rechazados: " << ceros << endl;
    cout << "total validos: " << total << endl;
    if (primero == false) {
        cout << "mayor: " << mayor << endl;
        cout << "menor: " << menor << endl;
    }
}

// reorganizar
void reorganizar() {
    if (top == NULL && front == NULL) {
        cout << "no hay datos" << endl;
        return;
    }

    // pila a lista
    Nodo *lista1 = NULL;
    Nodo *fin1 = NULL;
    while (top != NULL) {
        Nodo *aux = top;
        int v = aux->valor;
        top = top->next;
        delete aux;

        Nodo *nuevo = new Nodo;
        nuevo->valor = v;
        nuevo->next = NULL;
        if (lista1 == NULL) {
            lista1 = nuevo;
            fin1 = nuevo;
        } else {
            fin1->next = nuevo;
            fin1 = nuevo;
        }
    }

    // cola a lista
    Nodo *lista2 = NULL;
    Nodo *fin2 = NULL;
    while (front != NULL) {
        Nodo *aux = front;
        int v = aux->valor;
        front = front->next;
        delete aux;

        Nodo *nuevo = new Nodo;
        nuevo->valor = v;
        nuevo->next = NULL;
        if (lista2 == NULL) {
            lista2 = nuevo;
            fin2 = nuevo;
        } else {
            fin2->next = nuevo;
            fin2 = nuevo;
        }
    }
    rear = NULL;

    cout << "lista de la pila: ";
    Nodo *aux = lista1;
    while (aux != NULL) {
        cout << aux->valor << " ";
        aux = aux->next;
    }
    cout << endl;

    cout << "lista de la cola: ";
    aux = lista2;
    while (aux != NULL) {
        cout << aux->valor << " ";
        aux = aux->next;
    }
    cout << endl;

    // reconstruir arbol
    if (root != NULL) {
        liberarArbol(root);
        root = NULL;
    }
    aux = lista1;
    while (aux != NULL) {
        root = insertarArbol(root, aux->valor);
        aux = aux->next;
    }
    aux = lista2;
    while (aux != NULL) {
        root = insertarArbol(root, aux->valor);
        aux = aux->next;
    }

    cout << "arbol reconstruido" << endl;
    cout << "inorden: ";
    inorden(root);
    cout << endl;
    cout << "preorden: ";
    preorden(root);
    cout << endl;
    cout << "postorden: ";
    postorden(root);
    cout << endl;

    // liberar listas auxiliares
    while (lista1 != NULL) {
        Nodo *aux2 = lista1;
        lista1 = lista1->next;
        delete aux2;
    }
    while (lista2 != NULL) {
        Nodo *aux2 = lista2;
        lista2 = lista2->next;
        delete aux2;
    }
}

// liberar todo al salir
void liberar() {
    while (top != NULL) {
        Nodo *aux = top;
        top = top->next;
        delete aux;
    }
    while (front != NULL) {
        Nodo *aux = front;
        front = front->next;
        delete aux;
    }
    while (head != NULL) {
        Nodo *aux = head;
        head = head->next;
        delete aux;
    }
    while (headHist != NULL) {
        NodoD *aux = headHist;
        headHist = headHist->next;
        delete aux;
    }
    liberarArbol(root);
}

int main() {
    int op;
    do {
        cout << endl;
        cout << "Mynor arias 9941-24-18934" << endl;
        cout << "1. ingresar numeros" << endl;
        cout << "2. mostrar pila" << endl;
        cout << "3. mostrar cola" << endl;
        cout << "4. mostrar lista negativos" << endl;
        cout << "5. mostrar historial" << endl;
        cout << "6. construir bst" << endl;
        cout << "7. eliminar negativos magnitud menor a 10" << endl;
        cout << "8. buscar en bst" << endl;
        cout << "9. estadisticas" << endl;
        cout << "10. reorganizar" << endl;
        cout << "0. salir" << endl;
        cout << "opcion: ";
        cin >> op;

        switch (op) {
            case 1:
                ingresar();
                break;
            case 2:
                mostrarPila();
                break;
            case 3:
                mostrarCola();
                break;
            case 4:
                mostrarLista();
                break;
            case 5:
                mostrarHist();
                break;
            case 6:
                construirBST();
                break;
            case 7: {
                cout << "lista original: ";
                mostrarLista();
                int e = eliminarNegativos();
                cout << "lista despues: ";
                mostrarLista();
                cout << "eliminados: " << e << endl;
                negativos = negativos - e;
                break;
            }
            case 8: {
                if (root == NULL) {
                    cout << "primero construir el arbol" << endl;
                } else {
                    int v;
                    cout << "valor a buscar: ";
                    cin >> v;
                    NodoA *r = buscar(root, v);
                    if (r != NULL) {
                        cout << "encontrado" << endl;
                    } else {
                        cout << "no encontrado" << endl;
                    }
                }
                break;
            }
            case 9:
                estadisticas();
                break;
            case 10:
                reorganizar();
                break;
            case 0:
                liberar();
                cout << "fin" << endl;
                break;
            default:
                cout << "opcion invalida" << endl;
        }
    } while (op != 0);

    return 0;
}