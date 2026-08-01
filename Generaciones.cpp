#include <iostream>
#include <iomanip>

#include "Arreglos.hpp"

using std::cout;
using std::endl;
using std::setw;

//*****************************************************************************************

void PrimeraGeneracion(char **&arreglo, char **&copia, int filas, int columnas)
{
    for(int i = 0 ; i < filas ; ++i){
        for(int j = 0 ; j < columnas ; ++j){
            if(aleatorio(1,2) == 1){
                arreglo[i][j] = ' ';
                copia[i][j] = ' ';
            }else{
                arreglo[i][j] = '*';
                copia[i][j] = ' ';
            }
        }
    }
}

//*****************************************************************************************

bool HayBicho(char** arreglo, int i, int j) //Verifica si en la casilla [i][j] tiene un bicho
{
    if(arreglo[i][j] == '*'){
        return true;
    }
    return false;
}

//*****************************************************************************************

int ContadorDeVecinos(char** arreglo, int i, int j, int filas, int columnas) //Cuenta cuantos bichos hay alrededor de una casilla
{
    int contador_bichos = 0;

    for(int k = -1; k <= 1; ++k){
        for(int h = -1; h <= 1; ++h){

            int ni = i + k;
            int nj = j + h;

            //Verificar que no sea la celda actual y que esté dentro de los límites
            if((k != 0 || h != 0) && ni >= 0 && ni < filas && nj >= 0 && nj < columnas){
                if(arreglo[ni][nj] == '*'){
                    contador_bichos++;
                }
            }
        }
    }

    return contador_bichos;
}

//*****************************************************************************************

bool Tiene3o2vecinos(char** arreglo, int i, int j, int filas, int columnas) //Verifica si la CELDA VIVA [i][j] tiene 2 o 3 vecinos
{
    int contador_bichos = ContadorDeVecinos(arreglo, i, j, filas, columnas);

    if(contador_bichos == 2 || contador_bichos == 3){
        return true;
    }
    return false;
}

//*****************************************************************************************

bool Tiene3Vecinos(char** arreglo, int i, int j, int filas, int columnas) //Verifica si la CELDA NO VIVA tiene 3 bichos alado
{
    int contador_bichos = ContadorDeVecinos(arreglo, i, j, filas, columnas);

    if(contador_bichos == 3){
        return true;
    }
    return false;
}

//*****************************************************************************************

void SiguienteGeneracion(char**& SiguienteArreglo, int filas, int columnas, char** ArregloConstante)
{
    for(int i = 0 ; i < filas ; ++i){
        for(int j = 0 ; j < columnas ; ++j){

            if(HayBicho(ArregloConstante, i, j)){
                //Entra aquí cuando [i,j] SI tiene un bicho vivo

                if(Tiene3o2vecinos(ArregloConstante, i, j, filas, columnas)){
                    //Si tiene 2 o 3 vecinos, entonces sobrevive (no pasa nada)
                }else{
                    //Si no tiene 2 o 3 vecinos, entonces se muere
                    SiguienteArreglo[i][j] = ' ';
                }

            }else{
                //Entra aquí cuando [i,j] NO tiene un bicho vivo

                if(Tiene3Vecinos(ArregloConstante, i, j, filas, columnas)){
                    //Si la casilla No viva tiene exactamente 3 vecinos, entonces nace un bicho
                    SiguienteArreglo[i][j] = '*';
                }
            }
        }
    }
}

//*****************************************************************************************

void ImprimirTablero(char** arreglo, int filas, int columnas)
{
    for(int i = 0 ; i < filas ; ++i){
        for(int j = 0 ; j < columnas ; ++j){
            cout << setw(3) << *(*(arreglo + i) + j);
        }
        cout << endl;
    }
}
