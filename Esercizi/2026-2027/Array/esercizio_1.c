/**
 * Esercizio 1: Carica un vettore di interi e calcola somma, media, massimo e minimo.
 */
#include <stdio.h>

void carica_vettore(int v[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Inserire l'elemento all'indice %d: ", i);
        scanf("%d", &v[i]);
    }
}

int somma(int v[], int n) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        s += v[i];
    }
    return s;
}

double media(int v[], int n) {
    return (double)somma(v, n) / n;
}

int massimo(int v[], int n) {
    int max = v[0];
    for (int i = 1; i < n; i++) {
        if (v[i] > max) {
            max = v[i];
        }
    }
    return max;
}

int minimo(int v[], int n) {
    int min = v[0];
    for (int i = 1; i < n; i++) {
        if (v[i] < min) {
            min = v[i];
        }
    }
    return min;
}

int main() {

    int n = 5;
    int v[n];

    carica_vettore(v, n);

    printf("Somma: %d\n", somma(v, n));
    printf("Media: %.2f\n", media(v, n));
    printf("Massimo: %d\n", massimo(v, n));
    printf("Minimo: %d\n", minimo(v, n));

    return 0;
}