#include <stdio.h>

/**
 * @brief Punto di ingresso del programma: ordina un vettore mediante insertion sort
 * e lo stampa a schermo.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int vettore[] = { 20, 15, 3, 2, 5 };

    for (int i = 1; i < 5; i++) {
        int j = i - 1;
        int tmp = vettore[i];
        while (j >= 0 && vettore[j] > tmp) {
            vettore[j+1] = vettore[j];
            j--;
        }
        vettore[j+1] = tmp;
    }

    printf("[");
    for (int i = 0; i < 4; i++) {
        printf("%d, ", vettore[i]);
    }
    printf("%d]\n", vettore[4]);

    return 0;
}
