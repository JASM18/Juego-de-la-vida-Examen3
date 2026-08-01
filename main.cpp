/*
Nombre del archivo: Examen 3 bichos
Descripción: Este programa es como una simulacion de bichos. Es un tablero rectangular de dos dimensiones. Cada una de las celdas del tablero, pueden estar vivas (encendidas u ocupadas por un "bicho") o muertas (apagadas o desocupadas). Cada turno del juego consiste en crear una nueva generación de "bichos", es decir, un nuevo estado de las celdas del tablero. El estado de cada celda (vivo o muerto) depende de las ocho celdas que la rodean por completo.
Autor: Jesús Axel Sanchez Montoy
Fecha: 09 de Mayo del 2025
*/

#include <iostream>
#include <iomanip>
#include <windows.h>
#include <ctime>
#include <conio.h>

#include "Generaciones.hpp"
#include "CapturaSegura.hpp"
#include "Arreglos.hpp"
#include "Cursores.hpp"

#define MAX_FILAS 28
#define MAX_COLUMNAS 40

#define ESCAPE 27
#define ENTER 13

using namespace std;

int main()
{
    int filas, columnas;
    char tecla;

    cout << "EXAMEN 3 - El juego de la vida de Conway\n" << endl;

    cout << "N\243mero de filas [1, " << MAX_FILAS << "]: ";
    CapturarNumero(filas, "");

    while(filas < 1 || filas > MAX_FILAS){
        CapturarNumero(filas, "Error: Introduce un entero [1, 28]: ");
    }

    cout << endl;

    cout << "N\243mero de columnas [1, " << MAX_COLUMNAS << "]: ";
    CapturarNumero(columnas, "");

    while(columnas < 1 || columnas > MAX_COLUMNAS){
        CapturarNumero(columnas, "Error: Introduce un entero [1, 40]: ");
    }

    cout << endl;

    srand(time(NULL));

    //INICIA LA SIMULACION
    try{
        char**arreglo = CrearArreglo(filas, columnas);
        char**copia = CrearArreglo(filas, columnas);

        PrimeraGeneracion(arreglo, copia, filas, columnas);

        system("CLS");

        CambiarCursor(APAGADO);

        cout << "<ESC> para salir o <ENTER> para continuar..." << endl;
        ImprimirTablero(arreglo, filas, columnas);

        while(true){
            if(kbhit()){

                tecla = getch();

                if(tecla == ENTER){
                    MoverCursor(0,0);

                    //Guardamos la copia
                    for(int i = 0; i < filas; ++i){
                        for(int j = 0; j < columnas; ++j){
                            copia[i][j] = arreglo[i][j];
                        }
                    }

                    cout << "<ESC> para salir o <ENTER> para continuar..." << endl;

                    SiguienteGeneracion(arreglo, filas, columnas, copia);

                    ImprimirTablero(arreglo, filas, columnas);

                }else if(tecla == ESCAPE){
                    CambiarCursor(ENCENDIDO, MINI);
                    break;
                }
            }
        }

        DestruirArreglo(arreglo);
        DestruirArreglo(copia);

    }catch(bad_alloc &){
        cerr << "Error en la asignaci\242n de memoria" << endl;
    }

    cout << "\n\n";
    system("pause");
    return 0;
}
