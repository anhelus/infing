#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_AMICI 50       // Numero massimo di amici
#define MAX_PIETANZE 100   // Numero massimo di pietanze
#define PREZZO_MAX 50      // Prezzo massimo di una pietanza, in euro

/**
 * @brief Svuota il buffer di input fino al termine della riga corrente.
 */
void svuota_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Legge da tastiera un intero compreso in [min, max].
 *
 * La richiesta viene ripetuta finché l'utente non inserisce un valore valido.
 *
 * @param messaggio Messaggio da mostrare all'utente.
 * @param min Valore minimo ammesso.
 * @param max Valore massimo ammesso.
 * @return Il valore inserito dall'utente.
 */
int leggi_intero(const char* messaggio, int min, int max) {
    int valore;
    bool valido;
    do {
        printf("%s", messaggio);
        int letti = scanf("%d", &valore);
        if (letti == EOF) {
            printf("\nInput terminato inaspettatamente.\n");
            exit(1);
        }
        svuota_buffer();
        valido = (letti == 1 && valore >= min && valore <= max);
        if (!valido) {
            printf("Valore non valido! Inserire un intero compreso tra %d e %d.\n", min, max);
        }
    } while (!valido);
    return valore;
}

/**
 * @brief Carica da tastiera il prezzo di ciascuna pietanza, verificando che sia positivo.
 * @param prezzi Vettore in cui salvare i prezzi, in euro.
 * @param numPietanze Numero di pietanze.
 */
void carica_prezzi_utente(int prezzi[], int numPietanze) {
    char messaggio[128];
    for (int i = 0; i < numPietanze; i++) {
        snprintf(messaggio, sizeof(messaggio), "Prezzo della pietanza %d (euro): ", i + 1);
        prezzi[i] = leggi_intero(messaggio, 1, PREZZO_MAX);
    }
}

/**
 * @brief Carica in modo casuale il prezzo di ciascuna pietanza.
 *
 * Il prezzo viene rigenerato finché non è maggiore di zero.
 *
 * @param prezzi Vettore in cui salvare i prezzi, in euro.
 * @param numPietanze Numero di pietanze.
 */
void carica_prezzi_casuali(int prezzi[], int numPietanze) {
    for (int i = 0; i < numPietanze; i++) {
        do {
            prezzi[i] = rand() % (PREZZO_MAX + 1);
        } while (prezzi[i] <= 0);
        printf("Pietanza %d: %d euro\n", i + 1, prezzi[i]);
    }
}

/**
 * @brief Calcola il totale del conto.
 * @param prezzi Prezzi delle pietanze, in euro.
 * @param numPietanze Numero di pietanze.
 * @return La somma dei prezzi.
 */
int somma_conto(const int prezzi[], int numPietanze) {
    int totale = 0;
    for (int i = 0; i < numPietanze; i++) {
        totale += prezzi[i];
    }
    return totale;
}

/**
 * @brief Calcola la quota che ciascun amico deve pagare.
 * @param prezzi Prezzi delle pietanze, in euro.
 * @param numPietanze Numero di pietanze.
 * @param numAmici Numero di amici tra cui dividere il conto (maggiore di zero).
 * @return La quota individuale, in euro.
 */
double calcola_quota(const int prezzi[], int numPietanze, int numAmici) {
    // Il cast evita la divisione tra interi, che troncherebbe i centesimi
    return (double) somma_conto(prezzi, numPietanze) / numAmici;
}

/**
 * @brief Scrive su file il dettaglio del conto e la quota individuale.
 * @param nomeFile Percorso del file da creare.
 * @param prezzi Prezzi delle pietanze, in euro.
 * @param numPietanze Numero di pietanze.
 * @param quota Quota individuale, in euro.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool genera_conto(const char* nomeFile, const int prezzi[], int numPietanze, double quota) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "Consumazione\n");
    for (int i = 0; i < numPietanze; i++) {
        fprintf(fp, "Pietanza %d\t%d €\n", i + 1, prezzi[i]);
    }
    fprintf(fp, "A testa:\t%.2f €\n", quota);
    fclose(fp);
    return true;
}

/**
 * @brief Punto di ingresso del programma "Sparticonto".
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    srand(time(NULL));

    int numAmici = leggi_intero("Numero di amici: ", 1, MAX_AMICI);
    int numPietanze = leggi_intero("Numero di pietanze e bevande consumate: ", 1, MAX_PIETANZE);
    int prezzi[numPietanze];

    int modalita = leggi_intero("Caricamento dei prezzi (1 = manuale, 2 = casuale): ", 1, 2);
    if (modalita == 1) {
        carica_prezzi_utente(prezzi, numPietanze);
    } else {
        carica_prezzi_casuali(prezzi, numPietanze);
    }

    double quota = calcola_quota(prezzi, numPietanze, numAmici);
    printf("Totale: %d euro - A testa: %.2f euro\n", somma_conto(prezzi, numPietanze), quota);

    if (!genera_conto("conto.txt", prezzi, numPietanze, quota)) {
        printf("Errore nella creazione del file!\n");
        return 1;
    }
    printf("Conto salvato su conto.txt\n");
    return 0;
}
