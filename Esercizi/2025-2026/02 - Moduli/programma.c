#include <stdio.h>
#include "aritmetica.h"

/**
 * @brief Punto di ingresso del programma: usa le funzioni del modulo aritmetica.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int somma = aggiungi(2, 3);
    int prodotto = moltiplica(2, 3);
    printf("La somma di 2 e 3 e': %d \n", somma);
    printf("Il prodotto di 2 e 3 e': %d \n", prodotto);
    return 0;
}
