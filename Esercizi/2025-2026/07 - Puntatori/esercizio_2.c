#include <stdio.h>

/**
 * @brief Dereferenzia un puntatore a intero e verifica che il valore puntato
 * sia uguale a quello passato.
 * @param val Valore da confrontare.
 * @param ptr Puntatore al valore da confrontare (può essere NULL).
 */
void dereferenzia_compara_intero(int val, int* ptr) {
    printf("L'indirizzo di memoria di val è: %p\n", (void*)&val);
    printf("Confronto il valore %d con il valore puntato da %p...\n", val, (void*)ptr);
    // Controlliamo che il puntatore non sia NULL!
    if (ptr != NULL && val == *ptr) {
        printf("Corrispondenza trovata! Valore dereferenziato: %d\n", *ptr);
    } else {
        printf("Errore: il puntatore e' nullo o il valore non corrisponde.\n");
    }
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    int varInt = 10;
    dereferenzia_compara_intero(varInt, &varInt);
    int altraVarInt = 99;
    dereferenzia_compara_intero(varInt, &altraVarInt);

    return 0;
}
