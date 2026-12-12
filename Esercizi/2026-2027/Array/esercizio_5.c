#include <stdio.h>

void stampaArray(int v[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", v[i]);
    }
    printf("\n");
}

int main() {
    int n = 5;
    int v[n];

    // Load the array
    for (int i = 0; i < n; i++) {
        printf("Inserisci l'elemento %d: ", i + 1);
        scanf("%d", &v[i]);
    }

    // Print the array
    printf("Array inserito:\n");
    stampaArray(v, n);

    return 0;
}