#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SENSORI 100   // Numero massimo di sensori
#define CARICO_MIN 1      // Carico minimo generato, in tonnellate
#define CARICO_MAX 60     // Carico massimo generato, in tonnellate
#define LIMITE_MAX 100    // Valore massimo ammesso per il limite di sicurezza, in tonnellate

/**
 * @brief Mezzo in transito: sensore che lo ha rilevato e carico misurato.
 *
 * Teniamo insieme sensore e carico così che, dopo l'ordinamento,
 * ogni carico resti associato al sensore che lo ha registrato.
 */
typedef struct {
    int sensore;
    double carico;   // Peso del mezzo, in tonnellate
} Mezzo;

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
 * @brief Legge da tastiera un numero reale compreso in (min, max].
 *
 * La richiesta viene ripetuta finché l'utente non inserisce un valore valido.
 *
 * @param messaggio Messaggio da mostrare all'utente.
 * @param min Estremo inferiore (escluso).
 * @param max Estremo superiore (incluso).
 * @return Il valore inserito dall'utente.
 */
double leggi_reale(const char* messaggio, double min, double max) {
    double valore;
    bool valido;
    do {
        printf("%s", messaggio);
        int letti = scanf("%lf", &valore);
        if (letti == EOF) {
            printf("\nInput terminato inaspettatamente.\n");
            exit(1);
        }
        svuota_buffer();
        valido = (letti == 1 && valore > min && valore <= max);
        if (!valido) {
            printf("Valore non valido! Inserire un numero maggiore di %.2f e non superiore a %.2f.\n", min, max);
        }
    } while (!valido);
    return valore;
}

/**
 * @brief Simula le rilevazioni degli N sensori, generando carichi casuali.
 *
 * I carichi hanno una cifra decimale e sono compresi tra CARICO_MIN e CARICO_MAX tonnellate.
 *
 * @param mezzi Vettore in cui salvare le rilevazioni.
 * @param n Numero di sensori.
 */
void carica_mezzi(Mezzo mezzi[], int n) {
    for (int i = 0; i < n; i++) {
        mezzi[i].sensore = i + 1;
        mezzi[i].carico = CARICO_MIN + (rand() % ((CARICO_MAX - CARICO_MIN) * 10 + 1)) / 10.0;
    }
}

/**
 * @brief Mostra a schermo i carichi rilevati da ciascun sensore.
 * @param mezzi Rilevazioni dei sensori.
 * @param n Numero di sensori.
 */
void mostra_carichi(const Mezzo mezzi[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Sensore %d: %.1f t\n", mezzi[i].sensore, mezzi[i].carico);
    }
}

/**
 * @brief Ordina i mezzi dal più pesante al più leggero.
 *
 * È un selection sort, ma con l'ordinamento invertito: a ogni passo
 * si cerca il massimo anziché il minimo.
 *
 * @param mezzi Vettore di mezzi da ordinare (modificato sul posto).
 * @param n Numero di mezzi.
 */
void ordina_decrescente(Mezzo mezzi[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (mezzi[j].carico > mezzi[maxIdx].carico) {
                maxIdx = j;
            }
        }
        Mezzo tmp = mezzi[maxIdx];
        mezzi[maxIdx] = mezzi[i];
        mezzi[i] = tmp;
    }
}

/**
 * @brief Genera il report dei carichi su file, con un'allerta per ogni carico oltre il limite.
 *
 * Le allerte vengono mostrate anche a schermo.
 *
 * @param nomeFile Percorso del file da creare.
 * @param mezzi Mezzi ordinati per carico decrescente.
 * @param n Numero di mezzi.
 * @param limite Limite di sicurezza, in tonnellate.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool genera_report(const char* nomeFile, const Mezzo mezzi[], int n, double limite) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "REPORT STRESS STRUTTURALE PONTE\n");
    fprintf(fp, "Limite di sicurezza impostato: %.2f t\n", limite);

    int numCritici = 0;
    for (int i = 0; i < n; i++) {
        fprintf(fp, "Sensore %d: %.1f t", mezzi[i].sensore, mezzi[i].carico);
        if (mezzi[i].carico > limite) {
            fprintf(fp, " [ATTENZIONE: OLTRE LIMITE]");
            printf("ATTENZIONE: il sensore %d ha rilevato %.1f t, oltre il limite!\n",
                   mezzi[i].sensore, mezzi[i].carico);
            numCritici++;
        }
        fprintf(fp, "\n");
    }
    fprintf(fp, "Totale mezzi transitati: %d\n", n);
    fprintf(fp, "Totale mezzi oltre il limite: %d\n", numCritici);
    fclose(fp);
    return true;
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    srand(time(NULL));

    int n = leggi_intero("Numero di sensori di carico: ", 1, MAX_SENSORI);
    Mezzo mezzi[n];

    carica_mezzi(mezzi, n);
    mostra_carichi(mezzi, n);

    double limite = leggi_reale("Inserire il carico limite di sicurezza (t): ", 0, LIMITE_MAX);

    ordina_decrescente(mezzi, n);
    if (!genera_report("ponte.txt", mezzi, n, limite)) {
        printf("Errore: impossibile creare il file di report.\n");
        return 1;
    }
    printf("Report salvato su ponte.txt\n");
    return 0;
}
