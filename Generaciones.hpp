#ifndef GENERACIONES_HPP_INCLUDED
#define GENERACIONES_HPP_INCLUDED

void PrimeraGeneracion(char **&arreglo, char **&copiaArreglo, int filas, int columnas);

bool HayBicho(char** arreglo, int i, int j);

bool Tiene3o2vecinos(char** arreglo, int i, int j, int filas, int columnas);

bool Tiene3Vecinos(char** arreglo, int i, int j, int filas, int columnas);

void SiguienteGeneracion(char**& SiguienteArreglo, int filas, int columnas, char** ArregloConstante);

void ImprimirTablero(char** arreglo, int filas, int columnas);

#endif // GENERACIONES_HPP_INCLUDED
