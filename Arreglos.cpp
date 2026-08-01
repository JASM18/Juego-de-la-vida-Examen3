#include <windows.h>

//**********************************************************

char **CrearArreglo(int m, int n)
{
    char **arreglo = new char *[m];
    arreglo[0] = new char[m*n];
    for(int i = 1 ; i < m ; ++i){
        arreglo[i] = arreglo[i-1]+n;
    }

    return arreglo;
}

//**********************************************************

void DestruirArreglo(char **&arreglo)
{
    delete [] arreglo[0];
    delete [] arreglo;
    arreglo = NULL;
}

//**********************************************************

int aleatorio(int inicio, int fin)
{
    return inicio + rand() % (fin-inicio+1);
}
