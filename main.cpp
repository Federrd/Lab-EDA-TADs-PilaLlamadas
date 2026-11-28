#include <iostream>
#include "PilaLlamadas.h"

int main(){
    nodo pila;
    crearPila(pila);

    int opcion;
    int n, base, exp;
    int resultado;
    int maxProf = 0;
    bool overflow = false;

    do{
        cout << "\n================== Trabajo Obligatorio EDA =================" << endl;
        cout << " Equipo: Federico Duarte | Juan Deliotti | Facundo Cappuccio" << endl;
        cout << "============================================================" << endl;
        cout << "1. Ejecutar Factorial" << endl;
        cout << "2. Ejecutar Potencia" << endl;
        cout << "3. Mostrar pila actual" << endl;
        cout << "4. Mostrar profundidad maxima" << endl;
        cout << "5. Simular Stack Overflow" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        switch(opcion){
            case 1:
                cout << "n (0 a 12): ";
                cin >> n;
                if(n < 0 || n > 12){
                    cout << "Valor fuera de rango" << endl;
                }else{
                    vaciarPila(pila);
                    overflow = false;
                    maxProf = 0;
                    resultado = factorialREC(pila, n, 1, maxProf, overflow);
                    cout << "Resultado: " << resultado << endl;
                }
                pausa();
                break;

            case 2:
                cout << "base (0 a 10): ";
                cin >> base;
                cout << "exponente (0 a 9): ";
                cin >> exp;
                if(base < 0 || base > 10 || exp < 0 || exp > 9){
                    cout << "Valor fuera de rango" << endl;
                }else{
                    vaciarPila(pila);
                    overflow = false;
                    maxProf = 0;
                    resultado = potenciaREC(pila, base, exp, 1, maxProf, overflow);
                    cout << "Resultado: " << resultado << endl;
                }
                pausa();
                break;

            case 3:
                cout << "Pila actual:" << endl;
                mostrarPila(pila);
                pausa();
                break;

            case 4:
                cout << "Profundidad maxima de la ultima ejecucion: " << maxProf << endl;
                pausa();
                break;

            case 5:
                vaciarPila(pila);
                overflow = false;
                maxProf = 0;
                explosion(pila, 0, 1, maxProf, overflow);
                if(overflow){
                    mostrarPila(pila);
                    cout << "\n============================================================" << endl;
                    cout << "              !!! STACK OVERFLOW SIMULADO !!!" << endl;
                    cout << "============================================================" << endl;
                    cout << "Se alcanzo el limite de " << LIMITE << " llamadas apiladas." << endl;
                    cout << "La funcion no tiene caso base, por eso la pila no deja de crecer." << endl;
                    cout << "En un programa real se agotaria la memoria de la pila y el" << endl;
                    cout << "programa terminaria de golpe." << endl;
                    cout << "============================================================" << endl;
                }
                cout << "Profundidad alcanzada: " << maxProf << endl;
                pausa();
                break;

            case 0:
                vaciarPila(pila);
                cout << "Cerrando Programa..." << endl;
                break;

            default:
                cout << "Opcion invalida" << endl;
        }
    }while(opcion != 0);

    return 0;
}
