#include <stdio.h>
#include <stdbool.h>

/**
 * @brief Punto di ingresso del programma: ricerca binaria di una chiave
 * in un vettore ordinato in modo crescente.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int vettore[5] = { 2, 3, 5, 13, 20 };
    int key = 13;
    int low = 0;
    int high = 4;
    bool found = false;
    int medium;

    while (low <= high) {
        // La divisione tra interi è già troncata: non serve floor
        medium = (low + high) / 2;
        if (vettore[medium] == key) {
            found = true;
            break;
        } else {
            if (key < vettore[medium]) {
                high = medium - 1;
            } else {
                low = medium + 1;
            }
        }
    }
    if (found) {
        printf("Sono il Mastro di Chiavi! La chiave %d è presente!\n", key);
    } else {
        printf("Sono il Mastro di Chiavi! La chiave %d non è presente!\n", key);
    }

    return 0;
}
