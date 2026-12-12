#include <stdio.h>

/**
 * @brief Mostra l'uso di un puntatore a void: memorizza l'indirizzo di un carattere,
 * quindi lo converte nel tipo corretto per dereferenziarlo.
 * @param c Carattere da utilizzare.
 */
void puntatore_a_void(char c) {
    printf("Ricevuto il carattere '%c'.\n", c);
    void* genericPtr = &c;
    printf("L'indirizzo memorizzato nel puntatore a void e': %p\n", genericPtr);
    // Cast a puntatore del tipo corretto
    char* charPtr = (char*)genericPtr;
    printf("Dopo il cast, il valore dereferenziato e': '%c'\n", *charPtr);
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    puntatore_a_void('Z');
    return 0;
}
