#include <stdio.h>

/**
 * @brief Mostra l'indirizzo contenuto in un puntatore a intero e il valore puntato.
 * @param ptr Puntatore a intero (non nullo).
 */
void mostra_puntatore_intero(int* ptr) {
    printf("L'indirizzo del puntatore a intero e': %p\n", (void*)ptr);
    printf("Il valore puntato è: %d\n", *ptr);
}

/**
 * @brief Mostra l'indirizzo contenuto in un puntatore a double e il valore puntato.
 * @param ptr Puntatore a double (non nullo).
 */
void mostra_puntatore_decimale(double* ptr) {
    printf("L'indirizzo del puntatore a double e': %p\n", (void*)ptr);
    printf("Il valore puntato è: %.2f\n", *ptr);
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int varInt = 10;
    double varDouble = 20.5;
    int* puntVarInt = &varInt;
    mostra_puntatore_intero(puntVarInt);
    mostra_puntatore_decimale(&varDouble);
    return 0;
}
