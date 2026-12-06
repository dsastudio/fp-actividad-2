
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declaración de funciones existentes
void limpiar_buffer();
void jugar();
void puntuaciones();
void set_tablero(int tablero[12][12], char jugador);
void colocar_barco(int tablero[12][12], int longitud, int idbarco);

// Menú de Inicio Nivel 0
int main() {

    srand(time(NULL));
    char choice;

    do {
        printf("\n\n     \033[93mMENU INICIO\033[0m\n\n (A) JUGAR\n (B) VER PUNTUACIONES\n (C) SALIR\n\nElige una opción: ");
        scanf(" %c", &choice);
        limpiar_buffer();

        switch (choice) {
            case 'a':
            case 'A':
                jugar();
                break;
            case 'b':
            case 'B':
                puntuaciones();
                break;
            case 'c':
            case 'C':
                break;
            default:
                printf("\n\033[31mOpción no válida\033[0m\n");
        }
    } while (choice != 'C' && choice != 'c');
    return 0;
}


// Función Subproceso Jugar Nivel 1
void jugar() {
    int tableroA[12][12];
    int tableroB[12][12];

    printf("\n\n\033[31m ***   JUEGO EN DESARROLLO.  ***\033[0m\n\n");
    printf("\n\n\033[31m Sólo se van a generar y mostrar los tableros del jugador A y el jugador B\033[0m\n\n");
    printf("\n\n\033[31m Juego PROXIMAMENTE ! ! !\033[0m\n\n");
    printf("\n\n Pulsa <ENTER> para aceptar ");
    limpiar_buffer();

    set_tablero(tableroA,'A');
    set_tablero(tableroB,'B');
}

// Función Subproceso Set Tablero Nivel 2
void set_tablero(int tablero[12][12], char jugador) {

    // Se crea el tablero del jugador n x m inicializando con 0 en todas las casillas
    for (int n = 0; n < 12; n++)
    {
        for (int m = 0; m < 12; m++)
        {
            tablero[n][m] = 0;
        }
    }
    // Colocamos los 6 barcos con su idbarco, de longitudes 4, 3, 3, 2, 2, 2
    colocar_barco(tablero, 4, 1);
    colocar_barco(tablero, 3, 2);
    colocar_barco(tablero, 3, 3);
    colocar_barco(tablero, 2, 4);
    colocar_barco(tablero, 2, 5);
    colocar_barco(tablero, 2, 6);

    // Imprimimos el tablero del jugador 
    if (jugador == 'A') {
        printf("\n                \033[32m\033[40m JUGADOR %c \033[0m\n\n",jugador);
    } else {
        printf("\n                \033[35m\033[40m JUGADOR %c \033[0m\n\n",jugador);
    }
    printf("\033[40m    A   B   C   D   E   F   G   H   I   J   K   L \033[0m\n");

    for (int n = 0; n < 12; n++)
    {
        printf("\033[40m%2d \033[0m",n+1);
        for (int m = 0; m < 12; m++)
        {
            if (tablero[n][m] == 0)
            {
                // Agua en color azul
                printf("\033[96m 0 \033[0m ");
            }
            else
            {
                // Barcos en color amarillo
                printf("\033[43m\033[30m %d \033[0m ", tablero[n][m]);
            }
        }
        printf("\n");
        
    }
    // Está pendiente implementar la opción de aceptar el despliegue o generar otro
    printf("\n\n Pulsa <ENTER> para aceptar ");
    limpiar_buffer();
}

// Función Subproceso Colocar Barco Nivel 3
void colocar_barco(int tablero[12][12], int longitud, int idbarco) {

    // Se elige una casilla al azar stdlib.h y time.h (con srand(time(NULL) hace que sea aleatorio cada vez que se inicia)
    int x = rand() % 12;
    int y = rand() % 12;
    // Añadimos orientación horizontal o vertical
    int z = rand() % 2;
    char orientacion;

    if (z == 0)
    {
        orientacion = 'h';
    }
    else
    {
        orientacion = 'v';
    }

    // Si ponemos el barco horizontal
    if (orientacion == 'h')
    {

        // Se comprueba que cabe horizontalmente hacia la derecha
        if (y + longitud <= 12)
        {
            // Se comprueba que en un rectángulo de protección no hay nada, sin salirse del tablero para no obtener error al comprobar
            for (int columna = y - 1; columna < y + longitud + 1; columna++)
            {
                for (int fila = x - 1; fila <= x + 1; fila++)
                {
                    if (columna >= 0 && columna < 12 && fila >= 0 && fila < 12)
                    {
                        // Si hay algo ocupado volvemos a generar otra casilla
                        if (tablero[fila][columna] != 0)
                        {
                            colocar_barco(tablero, longitud, idbarco);
                            return;
                        }
                    }
                }
            }
            // Colocamos el barco
            for (int m = y; m < y + longitud; m++)
            {
                tablero[x][m] = idbarco;
            }
        }
        else
        {
            // Se sale del tablero, elegimos otra casilla
            colocar_barco(tablero, longitud, idbarco);
        }
        // Si no, la orientacion es vertical
    }
    else
    {
        // Se comprueba que cabe verticalmente hacia abajo
        if (x + longitud <= 12)
        {
            // Se comprueba que en un rectángulo de protección no hay nada, sin salirse del tablero para no obtener error al comprobar
            for (int columna = y - 1; columna <= y + 1; columna++)
            {
                for (int fila = x - 1; fila < x + longitud + 1; fila++)
                {
                    if (columna >= 0 && columna < 12 && fila >= 0 && fila < 12)
                    {
                        // Si hay algo ocupado volvemos a generar otra casilla
                        if (tablero[fila][columna] != 0)
                        {
                            colocar_barco(tablero, longitud, idbarco);
                            return;
                        }
                    }
                }
            }
            // Colocamos el barco
            for (int n = x; n < x + longitud; n++)
            {
                tablero[n][y] = idbarco;
            }
        }
        else
        {
            // Se sale del tablero, elegimos otra casilla
            colocar_barco(tablero, longitud, idbarco);
        }
    }
}


// Función Nivel 1 Ver Puntuaciones. Pendiente de implementar
void puntuaciones() {
    printf("\n\n\033[35m   * * *   MEJORES PUNTUACIONES   * * *\n\n\n             COMING SOON !!!\033[0m\n\nPulsa <Enter>   ");
    limpiar_buffer();
}


// Función de Utilidad para limpiar el buffer después de una entrada de datos
void limpiar_buffer() {
    while (getchar() != '\n');
}