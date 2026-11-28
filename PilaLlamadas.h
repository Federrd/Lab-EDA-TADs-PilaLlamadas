#ifndef PILALLAMADAS_H_INCLUDED
#define PILALLAMADAS_H_INCLUDED
#include <string>
using namespace std;

#define LIMITE 100 // maximo de llamadas apiladas antes del "Stack Overflow"

// registro con los datos de una llamada recursiva
typedef struct {
    int nivelRecursion;
    string nombreFuncion;
    int parametro;
} TRegistroLlamada;

// cada nodo de la pila guarda un registro de llamada
typedef struct Nodo{
    TRegistroLlamada dato;
    Nodo* sig;
}* nodo;

//Descripcion: crea una pila vacía
//Pre Condicion: ninguna
//Pos Condicion: se crea una pila vacía: esVacia(pila) es verdadero y cantidadElementos(pila) es 0
void crearPila(nodo &pila);

//Descripcion: indica si la pila no tiene elementos
//Pre Condicion: la pila fue creada con crearPila
//Pos Condicion: devuelve true si y solo si la pila está vacía. La pila no se modifica
bool esVacia(nodo pila);

//Descripcion: agrega una llamada nueva en el tope de la pila
//Pre Condicion: la pila fue creada con crearPila
//Pos Condicion: la cantidad de elementos aumenta en 1, tope(pila) contiene el registro reg,
//               y debajo del tope quedan los elementos anteriores en el mismo orden
void push(nodo &pila, TRegistroLlamada reg);

//Descripcion: elimina la llamada del tope y libera su memoria
//Pre Condicion: la pila debe tener elementos (!esVacia(pila))
//Pos Condicion: la cantidad de elementos disminuye en 1 y el nuevo tope es
//               el elemento que estaba justo debajo del anterior
void pop(nodo &pila);

//Descripcion: devuelve un puntero al nodo del tope, sin sacarlo
//Pre Condicion: la pila debe tener elementos (!esVacia(pila))
//Pos Condicion: devuelve el nodo del tope y la pila no se modifica
nodo tope(nodo pila);

//Descripcion: cuenta cuántas llamadas hay en la pila
//Pre Condicion: la pila fue creada con crearPila
//Pos Condicion: devuelve un int mayor o igual a 0, que es 0 si y solo si la pila
//               está vacía. La pila no se modifica
int cantidadElementos(nodo pila);

//Descripcion: imprime los elementos de la pila desde el tope hasta el fondo
//Pre Condicion: la pila fue creada con crearPila (puede estar vacía)
//Pos Condicion: la pila no se modifica. Si está vacía, se imprime un mensaje que lo indique
void mostrarPila(nodo pila);

//Descripcion: vacía la pila haciendo pop de todos sus elementos
//Pre Condicion: la pila fue creada con crearPila
//Pos Condicion: esVacia(pila) es verdadero
void vaciarPila(nodo &pila);

//Descripcion: calcula n! de forma recursiva, mostrando el PUSH al entrar y el POP al salir de cada llamada
//Pre Condicion: la pila fue creada con crearPila, 0 <= n <= 12 (para que el resultado entre en un int),
//               nivel >= 1 (se llama con nivel = 1)
//Pos Condicion: devuelve n! y la pila queda como estaba. Si se supera LIMITE, overflow es true
//               y la pila queda con las llamadas acumuladas
int factorialREC(nodo &pila, int n, int nivel, int &maxProf, bool &overflow);

//Descripcion: calcula base^exp de forma recursiva, mostrando el PUSH al entrar y el POP al salir de cada llamada
//Pre Condicion: la pila fue creada con crearPila, exp >= 0, nivel >= 1 (se llama con nivel = 1),
//               y que base^exp entre en un int
//Pos Condicion: devuelve base^exp y la pila queda como estaba. Si se supera LIMITE, overflow es true
//               y la pila queda con las llamadas acumuladas
int potenciaREC(nodo &pila, int base, int exp, int nivel, int &maxProf, bool &overflow);

//Descripcion: recursión infinita a propósito (sin caso base) para simular un Stack Overflow
//Pre Condicion: la pila fue creada con crearPila, nivel >= 1 (se llama con nivel = 1)
//Pos Condicion: se detiene al superar LIMITE con overflow en true y la pila queda con LIMITE llamadas
void explosion(nodo &pila, int n, int nivel, int &maxProf, bool &overflow);

//Descripcion: detiene la pantalla hasta que se escriba una letra y se presione ENTER
//Pre Condicion: ninguna
//Pos Condicion: se leyo una letra del teclado y el programa continúa. La pila no se modifica
void pausa();

#endif // PILALLAMADAS_H_INCLUDED
