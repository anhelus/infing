// Esercizio 1
#include <stdio.h>

/**
 * @brief Calcola il quadrato di un intero.
 * @param n Valore di cui calcolare il quadrato.
 * @return Il valore n * n.
 */
int quadrato(int n) {
    return n * n;
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int a = 3;
    printf("Il quadrato di %d è %d \n", a, quadrato(a));
    return 0;
}
