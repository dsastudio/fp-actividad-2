
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Definimos una función que coloca un barco

void colocarbarco (int tablero[12][12], int longitud, int idbarco) {

// Se elige una casilla al azar stdlib.h y time.h (con srand(time(NULL) hace que sea aleatorio cada vez que se inicia)
int x= rand() % 12;
int y= rand() % 12;

// Se comprueba que cabe horizontalmente hacia la derecha
if (y+longitud<=12) {

// y que las casillas propuestas no estén ocupadas ni tampoco las adyacentes
for (int columna=y-1; columna<y+longitud+1; columna++) {
// el if evita que si la celda está fuera de la matriz nos devuelva un error
    if (columna>=0 && columna <12) {
// Si la casilla es distinta de cero no vale así que tenemos que reiniciar la función con otra casilla random
        if (tablero[x][columna]!=0) {
            colocarbarco (tablero,longitud,idbarco);
            return;
        }
    }
}

// Se comprueba que no haya barcos adyacentes por abajo (incluidas diagonales) con la excepción de la última fila
if (x<11) {for (int columna=y-1; columna<y+longitud+1; columna++) {
    if (columna>=0 && columna <12){
        if (tablero[x+1][columna]!=0) {
            colocarbarco (tablero,longitud,idbarco);
            return;
        }
    }
}
}

// Se comprueba que no haya barcos adyacentes por arriba (incluidas diagonales) con la excepción de la primera fila
if (x>0) {for (int columna=y-1; columna<y+longitud+1; columna++) {
    if (columna>=0 && columna <12) {
        if (tablero[x-1][columna]!=0) {
            colocarbarco (tablero,longitud,idbarco);
            return;
        }
    }
}
}

for (int m = y; m < y + longitud; m++) { 
    tablero[x][m] = idbarco; 
};
} else {
colocarbarco (tablero,longitud,idbarco);
}
}


int main () {

srand(time(NULL));
int tablero1[12][12];

// Se crea el tablero del jugador 1 nxm inicializando con 0 en todas las casillas
for (int n = 0; n < 12; n++) {
    for (int m = 0; m < 12; m++) {
        tablero1[n][m] = 0;
    }
}
// Colocamos los 6 barcos con su idbarco, de longitudes 4, 3, 3, 2, 2, 2 
colocarbarco (tablero1,4,1);
colocarbarco (tablero1,3,2);
colocarbarco (tablero1,3,3);
colocarbarco (tablero1,2,4);
colocarbarco (tablero1,2,5);
colocarbarco (tablero1,2,6);

// Imprimimos el tablero del jugador 1
for (int n = 0; n < 12; n++) {
    for (int m = 0; m < 12; m++) {
        if (tablero1[n][m]==0){
            // Agua en color azul
        printf ("\033[34m 0 \033[0m ");
    } else {
        // Barcos en color amarillo
        printf ("\033[43m\033[30m %d \033[0m ", tablero1[n][m]);
    }
}
    printf("\n");
}
return 0;
}

