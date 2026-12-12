#include <stdio.h>

/**
 * @brief Dati anagrafici di uno studente.
 */
typedef struct studente
{
    char nome[32];
    char cognome[32];
    int matricola;
} STUDENTE;

/**
 * @brief Lettura di un contatore, intera o decimale.
 *
 * Essendo una union, i due campi condividono la stessa area di memoria:
 * è valido soltanto l'ultimo campo scritto.
 */
typedef union lettura
{
    long letturaInt;
    float letturaFloat;
} LETTURA;

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    STUDENTE wWhite = {
        .nome = "Walter",
        .cognome = "White",
        .matricola = 123456
    };

    LETTURA lGas = {
        .letturaFloat = 12.34f,
    };

    printf("Nome:\t\t%s\nCognome:\t%s\nMatricola:\t%d\n", wWhite.nome, wWhite.cognome, wWhite.matricola);
    printf("Lettura contatore gas: %f\n", lGas.letturaFloat);
    return 0;
}
