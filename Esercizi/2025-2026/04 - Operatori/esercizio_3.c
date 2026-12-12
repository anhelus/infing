// Esercizio 3
#include <stdio.h>

/**
 * @brief Confronta gli intervalli [a, b] e [c, d].
 *
 * Stampa il maggiore tra gli estremi inferiori, il minore tra gli estremi
 * superiori e indica se i due intervalli hanno lo stesso numero di elementi.
 *
 * @param a Estremo inferiore del primo intervallo.
 * @param b Estremo superiore del primo intervallo.
 * @param c Estremo inferiore del secondo intervallo.
 * @param d Estremo superiore del secondo intervallo.
 */
void compara_intervalli(int a, int b, int c, int d) {
    int maxEstremoInferiore = a;
    int minEstremoSuperiore = b;
    if (c > a) {
        maxEstremoInferiore = c;
    }
    if (d < b) {
        minEstremoSuperiore = d;
    }
    printf("Il maggiore tra gli estremi inferiori e' %d\n", maxEstremoInferiore);
    printf("Il minore tra gli estremi superiori e' %d\n", minEstremoSuperiore);
    // Ricordiamo che il numero di elementi nell'intervallo [a, b] è dato da b - a + 1!
    if ((b - a + 1) != (d - c + 1)) {
        printf("Gli intervalli non hanno lo stesso numero di elementi\n");
    } else {
        printf("Gli intervalli hanno lo stesso numero di elementi\n");
    }
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    compara_intervalli(2, 4, 5, 7);
    return 0;
}
