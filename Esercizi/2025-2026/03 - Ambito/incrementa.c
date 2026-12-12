#include <stdio.h>

/**
 * @brief Incrementa un contatore locale e ne restituisce il valore.
 *
 * Il contatore è una variabile locale: viene ricreata (e quindi azzerata)
 * a ogni chiamata, per cui il valore restituito sarà sempre 1.
 *
 * @return Il valore del contatore dopo l'incremento.
 */
int incrementa() {
    int contatore = 0;
    return ++contatore;
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    printf("Il valore del contatore è %d\n", incrementa()); // Stamperà 1
    printf("Il valore del contatore è %d\n", incrementa()); // Stamperà sempre 1!
    return 0;
}
