#include <stdio.h>

/**
 * @brief Punto di ingresso del programma: ordina un vettore mediante selection sort
 * e lo stampa a schermo.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int vettore[5] = { 20, 13, 5, 3, 2 };
    for (int i = 0; i < 5; i++) {
        int k = i;
        for (int j = i + 1; j < 5; j++) {
            if (vettore[j] < vettore[k]) {
                k = j;
            }
        }
        int tmp = vettore[k];
        vettore[k] = vettore[i];
        vettore[i] = tmp;
    }
    printf("[");
    for (int i = 0; i < 4; i++) {
        printf("%d, ", vettore[i]);
    }
    printf("%d]\n", vettore[4]);
    return 0;
}
