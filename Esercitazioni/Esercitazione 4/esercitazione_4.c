#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LETTURE 1000      // Numero massimo di letture gestibili
#define TEMP_MIN_SCALA 15     // Temperatura minima considerata in scala (C)
#define TEMP_MAX_SCALA 25     // Temperatura massima considerata in scala (C)
#define TEMP_MIN_GENERATA 0   // Temperatura minima generata dal sensore simulato (C)
#define TEMP_MAX_GENERATA 40  // Temperatura massima generata dal sensore simulato (C)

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
 * @brief Simula N letture del sensore, generando temperature casuali.
 * @param temperature Vettore in cui salvare le letture, in gradi centigradi.
 * @param n Numero di letture.
 */
void carica_temperature(int temperature[], int n) {
    for (int i = 0; i < n; i++) {
        temperature[i] = TEMP_MIN_GENERATA + rand() % (TEMP_MAX_GENERATA - TEMP_MIN_GENERATA + 1);
    }
}

/**
 * @brief Verifica se una temperatura è in scala.
 *
 * Si assume che, in un supermercato, una temperatura plausibile sia
 * compresa tra TEMP_MIN_SCALA e TEMP_MAX_SCALA: si tratta di una scelta progettuale.
 *
 * @param temperatura Temperatura da verificare, in gradi centigradi.
 * @return true se la temperatura è in scala, false altrimenti.
 */
bool in_scala(int temperatura) {
    return temperatura >= TEMP_MIN_SCALA && temperatura <= TEMP_MAX_SCALA;
}

/**
 * @brief Anomaly detection: mostra a schermo ogni lettura, segnalando quelle fuori scala.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture.
 */
void rileva_anomalie(const int temperature[], int n) {
    for (int i = 0; i < n; i++) {
        if (in_scala(temperature[i])) {
            printf("Lettura %d: %d C - OK\n", i + 1, temperature[i]);
        } else {
            printf("Lettura %d: %d C - ATTENZIONE: anomalia rilevata!\n", i + 1, temperature[i]);
        }
    }
}

/**
 * @brief Conta le letture in scala.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture.
 * @return Il numero di letture in scala.
 */
int conta_in_scala(const int temperature[], int n) {
    int conteggio = 0;
    for (int i = 0; i < n; i++) {
        if (in_scala(temperature[i])) {
            conteggio++;
        }
    }
    return conteggio;
}

/**
 * @brief Calcola la media delle sole letture in scala.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture.
 * @return La media delle letture in scala, oppure 0 se non ce n'è nessuna
 *         (così da evitare la divisione per zero).
 */
double calcola_media(const int temperature[], int n) {
    int somma = 0;
    int numValide = 0;
    for (int i = 0; i < n; i++) {
        if (in_scala(temperature[i])) {
            somma += temperature[i];
            numValide++;
        }
    }
    if (numValide == 0) {
        return 0;
    }
    return (double) somma / numValide;
}

/**
 * @brief Calcola la percentuale di letture fuori scala sul totale.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture (maggiore di zero).
 * @return La percentuale di letture fuori scala, tra 0 e 100.
 */
double calcola_percentuale_errori(const int temperature[], int n) {
    int numErrate = n - conta_in_scala(temperature, n);
    return (double) numErrate / n * 100.0;
}

/**
 * @brief Salva su file il report delle temperature.
 * @param nomeFile Percorso del file da creare.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool salva_report(const char* nomeFile, const int temperature[], int n) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "REPORT TEMPERATURE\n");
    if (conta_in_scala(temperature, n) > 0) {
        fprintf(fp, "Temperatura media: %.0f C\n", calcola_media(temperature, n));
    } else {
        fprintf(fp, "Temperatura media: non disponibile (nessuna lettura in scala)\n");
    }
    fprintf(fp, "Percentuale letture errate: %.0f%%\n", calcola_percentuale_errori(temperature, n));
    fclose(fp);
    return true;
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    // srand va chiamata una sola volta, all'avvio del programma
    srand(time(NULL));

    int n = leggi_intero("Numero di misurazioni effettuate: ", 1, MAX_LETTURE);
    int temperature[n];

    carica_temperature(temperature, n);
    rileva_anomalie(temperature, n);

    if (!salva_report("sensore.txt", temperature, n)) {
        printf("Errore nell'apertura del file!\n");
        return 1;
    }
    printf("Report salvato su sensore.txt\n");
    return 0;
}
