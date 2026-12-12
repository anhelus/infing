#include <stdio.h>

/**
 * @brief Punto di ingresso del programma: ordina un vettore mediante bubble sort
 * e lo stampa a schermo.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int vettore[5] = { 20, 13, 5, 3, 2 };

    for (int i = 0; i < 5; i++) {
        for (int j = 4; j > i; j--) {
            if (vettore[j] < vettore[j-1]) {
                int tmp = vettore[j];
                vettore[j] = vettore[j-1];
                vettore[j-1] = tmp;
            }
        }
    }

    printf("[");
    for (int i = 0; i < 4; i++) {
        printf("%d, ", vettore[i]);
    }
    printf("%d]\n", vettore[4]);

    return 0;
}
