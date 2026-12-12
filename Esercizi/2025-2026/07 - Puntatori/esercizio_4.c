#include <stdio.h>

/**
 * @brief Incrementa un intero passato per valore.
 *
 * La funzione lavora su una copia: la variabile del chiamante non viene modificata,
 * per cui il nuovo valore deve essere restituito.
 *
 * @param x Valore da incrementare.
 * @return Il valore incrementato.
 */
int incrementa_per_valore(int x) {
    printf("[INCREMENTA PER VALORE] - Il valore di x è %d\n", x);
    x++;
    printf("[INCREMENTA PER VALORE] - Il valore incrementato è %d\n", x);
    return x;
}

/**
 * @brief Incrementa un intero passato per riferimento.
 *
 * La procedura modifica direttamente la variabile del chiamante.
 *
 * @param ptrX Puntatore alla variabile da incrementare.
 */
void incrementa_per_riferimento(int* ptrX) {
    printf("[INCREMENTA PER RIFERIMENTO] - Il valore di x è %d\n", *ptrX);
    // Dereferenziamo il puntatore e incrementiamo il valore puntato.
    (*ptrX)++;
    printf("[INCREMENTA PER RIFERIMENTO] - Il valore incrementato è: %d\n", *ptrX);
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int x = 10;
    // 1. Passaggio per valore
    printf("Passaggio per valore\nIl valore di x prima della chiamata è: %d\n", x);
    x = incrementa_per_valore(x);
    printf("Il valore di x dopo la chiamata è: %d\n", x);
    // 2. Passaggio per riferimento
    printf("Passaggio per riferimento\nIl valore di x prima della chiamata è: %d\n", x);
    incrementa_per_riferimento(&x);
    printf("Il valore di x dopo la chiamata è: %d\n", x);
    return 0;
}
