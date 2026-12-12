// Esercizio 2
#include <stdio.h>
#include <stdbool.h>

/**
 * @brief Verifica se un intero è pari.
 * @param n Valore da verificare.
 * @return true se n è pari, false altrimenti.
 */
bool numero_pari(int n) {
    if (n % 2 == 0) {
        return true;
    }
    return false;
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int pari = 4;
    int dispari = 5;
    printf("Il valore di %d è pari? %d\n", pari, numero_pari(pari));
    printf("Il valore di %d è pari? %d\n", dispari, numero_pari(dispari));
    return 0;
}
