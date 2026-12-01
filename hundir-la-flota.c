








// bucle anidado para crear el tablero del jugador 1 nxm (12x12) con 0 en todas las casillas
for (int n = 0; n < 12; n++) {
    for (int m = 0; m < 12; m++) {
        tablero1[n][m] = 0;
    }
}

// bucle anidado para imprimir el tablero del jugador 1
for (int n = 0; n < 12; n++) {
    for (int m = 0; m < 12; m++) {
        printf ("%d ", tablero1[n][m]);
    }
    printf("\n");
}
