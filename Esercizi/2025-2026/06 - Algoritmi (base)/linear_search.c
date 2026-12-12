#include <stdio.h>
#include <stdbool.h>

/**
 * @brief Punto di ingresso del programma: ricerca lineare di una chiave in un vettore.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int vettore[5] = { 20, 13, 5, 3, 2 };
    int key = 13;
    bool found = false;

    for (int i = 0; i < 5; i++) {
        if (vettore[i] == key)
            found = true;
    }
    if (found) {
        printf("Sono il Mastro di Chiavi! La chiave %d è presente!\n", key);
    } else {
        printf("Sono il Mastro di Chiavi! La chiave %d non è presente!\n", key);
    }

    return 0;
}
