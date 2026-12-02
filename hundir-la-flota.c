
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Definimos una función que coloca un barco

void colocarbarco (int tablero[12][12], int longitud, int idbarco) {

// Se elige una casilla al azar stdlib.h y time.h (con srand(time(NULL) hace que sea aleatorio cada vez que se inicia)
int x= rand() % 12;
int y= rand() % 12;
// Añadimos orientación horizontal o vertical
int z= rand() % 2;
char orientacion;

if (z==0){
    orientacion='h';
} else {orientacion='v';
}

// Si ponemos el barco horizontal
if (orientacion == 'h') {

// Se comprueba que cabe horizontalmente hacia la derecha
    if (y+longitud<=12) {
    // Se comprueba que en un rectángulo de protección no hay nada, sin salirse del tablero para no obtener error al comprobar
        for (int columna=y-1; columna<y+longitud+1; columna++) {
            for (int fila=x-1; fila<=x+1; fila++) {
                if (columna>=0 && columna <12 && fila>=0 && fila <12) {
                    // Si hay algo ocupado volvemos a generar otra casilla
                    if (tablero[fila][columna]!=0) {
                        colocarbarco (tablero,longitud,idbarco);
                        return;
                    }
                }
            }
        }  
    // Colocamos el barco
    for (int m = y; m < y + longitud; m++) { 
    tablero[x][m] = idbarco;
    }   
    } else {
    // Se sale del tablero, elegimos otra casilla
    colocarbarco (tablero,longitud,idbarco);
    }
    // Si no, la orientacion es vertical
} else {
    // Se comprueba que cabe horizontalmente hacia abajo
    if (x+longitud<=12) {
    // Se comprueba que en un rectángulo de protección no hay nada, sin salirse del tablero para no obtener error al comprobar
        for (int columna=y-1; columna<=y+1; columna++) {
            for (int fila=x-1; fila<=x+longitud+1; fila++) {
                if (columna>=0 && columna <12 && fila>=0 && fila <12) {
                    // Si hay algo ocupado volvemos a generar otra casilla
                    if (tablero[fila][columna]!=0) {
                        colocarbarco (tablero,longitud,idbarco);
                        return;
                    }
                }
            }
        }  
    // Colocamos el barco
    for (int n = x; n < x + longitud; n++) { 
    tablero[n][y] = idbarco;
    }   
    } else {
    // Se sale del tablero, elegimos otra casilla
    colocarbarco (tablero,longitud,idbarco);
    }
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

