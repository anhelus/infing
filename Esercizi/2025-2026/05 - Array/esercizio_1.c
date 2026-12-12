#include <stdio.h>

/**
 * @brief Punto di ingresso del programma: stampa l'occupazione in memoria
 * di due tensori 3x3x3, uno di interi e uno di double.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int tensoreInt[3][3][3];
    double tensoreDouble[3][3][3];
    // sizeof restituisce un valore di tipo size_t, che si stampa con %zu
    printf("Byte totali (int): %zu\n", sizeof(tensoreInt));
    printf("Byte totali (double): %zu\n", sizeof(tensoreDouble));
    return 0;
}
