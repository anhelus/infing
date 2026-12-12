#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Punto di ingresso del programma: converte due stringhe in un intero
 * e in un decimale, componendo poi una stringa di output con sprintf.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    char strInt[] = "123";
    char strFloat[] = "1.23";
    char output[64];
    int outInt = atoi(strInt);
    double outFloat = atof(strFloat);
    sprintf(output, "Intero: %d\nFloat: %f\n", outInt, outFloat);
    // Non passiamo mai una stringa variabile come formato di printf!
    printf("%s", output);
    return 0;
}
