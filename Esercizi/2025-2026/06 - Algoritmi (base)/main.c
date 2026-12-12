#include <stdio.h>
#include <stdbool.h>

/**
 * @brief Punto di ingresso del programma: ricerca lineare di un elemento,
 * con le versioni (commentate) dei tre algoritmi di ordinamento.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int vettore[] = { 20, 15, 3, 2, 5 };
    int daCercare = 16;
    bool trovato = false;
    for (int i = 0; i < 5; i++) {
        if (vettore[i] == daCercare) {
            trovato = true;
        }
    }
    
    if (!trovato) {
        printf("Non ho trovato l'elemento!\n");
    }


    // Selection sort
    // for (int i = 0; i < 5; i++) {
    //     int k = i;
    //     for (int j = i + 1; j < 5; j++) {
    //         if (vettore[j] < vettore[k]) {
    //             k = j;
    //         }
    //     }
    //     int tmp = vettore[k];
    //     vettore[k] = vettore[i];
    //     vettore[i] = tmp;
    // }

    // Bubble sort
    // for (int i = 1; i < 5; i++) {
    //     for (int j = 4; j >= i; j--) {
    //         if (vettore[j] < vettore[j-1]) {
    //             int tmp = vettore[j];
    //             vettore[j] = vettore[j-1];
    //             vettore[j-1] = tmp;
    //         }
    //     }
    // }

    // Insertion sort
    // for (int i = 1; i < 5; i++) {
    //     int j = i - 1;
    //     int tmp = vettore[i];
    //     while (j >= 0 && vettore[j] > tmp) {
    //         vettore[j+1] = vettore[j];
    //         j--;
    //     }
    //     vettore[j+1] = tmp;
    // }

    // Stampa a schermo
    // printf("[");
    // for (int i = 0; i < 4; i++) {
    //     printf("%d, ", vettore[i]);
    // }
    // printf("%d]\n", vettore[4]);
    return 0;
}
