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

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int n = 5;
    int v[n];

    carica_vettore(v, n);

    stampa_vettore(v, n);

    swap(&v[0], &v[n - 1]);

    stampa_vettore(v, n);

    return 0;
}