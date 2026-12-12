#include <stdio.h>

void carica_vettore(int v[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Inserire l'elemento all'indice %d: ", i);
        scanf("%d", &v[i]);
    }
}

void stampa_vettore(int v[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", v[i]);
    }
    printf("\n");
}

void incrementa(int *v) {
    (*v)++;
}

int main() {
    int n = 5;
    int v[n];

    carica_vettore(v, n);

    stampa_vettore(v, n);

    for (int i = 0; i < n; i++) {
        incrementa(&v[i]);
    }

    stampa_vettore(v, n);

    return 0;
}