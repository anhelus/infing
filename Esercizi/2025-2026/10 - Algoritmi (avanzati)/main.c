#include <stdio.h>
#include <stdbool.h>
#include "sorting.h"
#include "search.h"

/**
 * @brief Punto di ingresso del programma: ordina un vettore e vi ricerca un valore
 * mediante ricerca binaria.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int vettore[] = {5, 2, 20, 13, 3};
    int size = sizeof(vettore) / sizeof(vettore[0]);
    int daCercare = 20;
    // La ricerca binaria richiede un vettore ordinato!
    selection_sort(vettore, size);
    bool found = binary_search(vettore, size, daCercare);
    if (found) {
        printf("Il valore %d e' presente nel vettore.\n", daCercare);
    } else {
        printf("Il valore %d non e' presente nel vettore.\n", daCercare);
    }
    return 0;
}
