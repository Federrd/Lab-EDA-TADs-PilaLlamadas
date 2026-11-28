#include <iostream>
#include "PilaLlamadas.h"

//*****************Implementacion de funciones*****************

void crearPila(nodo &pila){

  pila = NULL; //Creamos la pila

}

bool esVacia(nodo pila){
    if(pila==NULL){
        return true;
    }else{
    return false;
    }
}

void push(nodo &pila, TRegistroLlamada reg){

    // 1) Creamos el nodo nuevo
    nodo nuevo = new Nodo;

    // 2) Le copiamos el registro completo
    nuevo->dato = reg;

    // 3) Lo enganchamos con el tope actual
    nuevo->sig = pila;

    // 4) El nodo nuevo pasa a ser el tope
    pila = nuevo;
}

void pop(nodo &pila){

    nodo aux = pila; // 1) Guardamos el nodo del tope para no perder su dirección

    pila = pila->sig; // 2) El tope pasa a ser el nodo que está debajo

    delete aux; // 3) Liberamos la memoria del nodo que sacamos
}

nodo tope(nodo pila){

    // Devolvemos el nodo que está en el tope
    return pila;
}

int cantidadElementos(nodo pila){

    // 1) El contador arranca en 0
    int contador = 0;

    // 2) Puntero para recorrer la pila, empieza en el tope
    nodo actual = pila;

    // 3) Mientras queden nodos por contar
    while(actual != NULL){
        contador ++;     // contamos este nodo
        actual = actual->sig;// avanzamos al nodo siguiente
    }

    // 4) Devolvemos el resultado
    return contador;
}

void mostrarPila(nodo pila){

    // 1) Si la pila está vacía, avisamos
    if(esVacia(pila)){
        cout << "La Pila se encuentra vacia" << endl;
    }else{
        // 2) Recorremos desde el tope hasta el fondo
        nodo actual = pila;
        while(actual != NULL){
            // 3) Imprimimos la llamada con el formato  nivel 1: factorial(3)
            cout << "nivel " << actual->dato.nivelRecursion<< ": " << actual->dato.nombreFuncion << "(" << actual->dato.parametro << ")" << endl;
            actual = actual->sig;
        }
    }
}

void vaciarPila(nodo &pila){

    // Mientras queden llamadas, sacamos la de arriba
    while(!esVacia(pila)){
        pop(pila);
    }
}

int factorialREC(nodo &pila, int n, int nivel, int &maxProf, bool &overflow){

    int resultado = 0;

    // 1) Si la pila ya está llena, simulamos el Stack Overflow
    if(cantidadElementos(pila) >= LIMITE){
        overflow = true;
    }else{
        // 2) Armamos el registro de esta llamada y lo apilamos
        TRegistroLlamada reg;
        reg.nivelRecursion = nivel;
        reg.nombreFuncion = "Factorial";
        reg.parametro = n;
        push(pila, reg);

        // 3) Mostramos el PUSH
        cout << "PUSH: factorial(" << n << ") -> Nivel " << nivel;
        if(n == 0){
            cout << " (Caso base)";
        }
        cout << endl;

        // 4) Actualizamos la profundidad máxima
        if(nivel > maxProf){
            maxProf = nivel;
        }

        // 5) Caso base: factorial(0) = 1
        if(n == 0){
            resultado = 1;
        }else{
            // 6) Caso recursivo: n * factorial(n-1), un nivel más abajo
            resultado = n * factorialREC(pila, n - 1, nivel + 1, maxProf, overflow);
        }

        // 7) Al salir mostramos el POP y sacamos la llamada, salvo que haya habido overflow
        if(!overflow){
            cout << "POP: factorial(" << n << ") retorna " << resultado << endl;
            pop(pila);
        }
    }
    return resultado;
}



int potenciaREC(nodo &pila, int base, int exp, int nivel, int &maxProf, bool &overflow){

    int resultado = 0;

    // 1) Si la pila ya está llena, simulamos el Stack Overflow
    if(cantidadElementos(pila) >= LIMITE){
        overflow = true;
    }else{
        // 2) Armamos el registro de esta llamada y lo apilamos
        TRegistroLlamada reg;
        reg.nivelRecursion = nivel;
        reg.nombreFuncion = "Potencia";
        reg.parametro = exp;
        push(pila, reg);

        // 3) Mostramos el PUSH
        cout << "PUSH: potencia(" << base << "," << exp << ") -> Nivel " << nivel;
        if(exp == 0){
            cout << " (Caso base)";
        }
        cout << endl;

        // 4) Actualizamos la profundidad máxima
        if(nivel > maxProf){
            maxProf = nivel;
        }

        // 5) Caso base: cualquier número elevado a 0 es 1
        if(exp == 0){
            resultado = 1;
        }else{
            // 6) Caso recursivo: base * base^(exp-1)
            resultado = base * potenciaREC(pila, base, exp - 1, nivel + 1, maxProf, overflow);
        }

        // 7) Al salir mostramos el POP y sacamos la llamada, salvo que haya habido overflow
        if(!overflow){
            cout << "POP: potencia(" << base << "," << exp << ") retorna " << resultado << endl;
            pop(pila);
        }
    }
    return resultado;
}

void explosion(nodo &pila, int n, int nivel, int &maxProf, bool &overflow){

    // 1) Si la pila está llena, ahí ocurre el Stack Overflow
    if(cantidadElementos(pila) >= LIMITE){
        overflow = true;
    }else{
        // 2) Apilamos esta llamada
        TRegistroLlamada reg;
        reg.nivelRecursion = nivel;
        reg.nombreFuncion = "overflow_simulador";
        reg.parametro = n;
        push(pila, reg);

        // 3) Actualizamos la profundidad máxima
        if(nivel > maxProf){
            maxProf = nivel;
        }

        // 4) Recursión SIN caso base y SIN pop: es a propósito
        explosion(pila, n+1, nivel+1, maxProf, overflow);
    }
}

void pausa(){

    char tecla;

    // Esperamos a que se escriba una letra para seguir
    cout << "Escriba una letra y presione ENTER para continuar: ";
    cin >> tecla;
}
