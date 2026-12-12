/**
 * Esercizio 2: Carica un vettore di interi e cerca un elemento al suo interno.
 */
#include <stdio.h>
#include <stdbool.h>

void carica_vettore(int v[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Inserire l'elemento all'indice %d: ", i);
        scanf("%d", &v[i]);
    }
}

bool ricerca_lineare_a(int v[], int n, int d) {
    bool trovato = false;
    for (int i = 0; i < n; i++) {        
        trovato = trovato || (v[i] == d);
    }
    return trovato;
}

bool ricerca_lineare_b(int v[], int n, int d) {
    for (int i = 0; i < n; i++) {        
        if (v[i] == d) {
            return true;
        }
    }
    return false;
}

int main() {
    int n = 5;
    int v[n];

    // Load the array
    carica_vettore(v, n);

    int elemento;
    printf("Inserisci l'elemento da cercare: ");
    scanf("%d", &elemento);

    if (ricerca_lineare_b(v, n, elemento)) {
        printf("Elemento %d trovato nell'array.\n", elemento);
    } else {
        printf("Elemento %d non trovato nell'array.\n", elemento);
    }

    return 0;
}
