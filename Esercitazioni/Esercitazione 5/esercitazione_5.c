#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SILOS 100        // Numero massimo di silos gestibili
#define CAPACITA_MIN 100     // Capacità minima di un silos, in tonnellate
#define CAPACITA_MAX 1000    // Capacità massima di un silos, in tonnellate

/**
 * @brief Silos di grano: capacità massima e livello di riempimento attuale.
 */
typedef struct {
    int capacita;   // Capacità massima, in tonnellate
    int livello;    // Grano attualmente presente, in tonnellate
} Silos;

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
 * @brief Genera in modo casuale capacità e livello di riempimento di ciascun silos.
 * @param silos Vettore di silos da caricare.
 * @param n Numero di silos.
 */
void carica_silos(Silos silos[], int n) {
    for (int i = 0; i < n; i++) {
        silos[i].capacita = CAPACITA_MIN + rand() % (CAPACITA_MAX - CAPACITA_MIN + 1);
        silos[i].livello = rand() % (silos[i].capacita + 1);
    }
}

/**
 * @brief Calcola la percentuale di riempimento di un silos.
 * @param s Silos da analizzare.
 * @return La percentuale di riempimento, tra 0 e 100.
 */
double percentuale_riempimento(Silos s) {
    return (double) s.livello / s.capacita * 100.0;
}

/**
 * @brief Calcola la quantità di grano da ordinare per riempire completamente un silos.
 * @param s Silos da analizzare.
 * @return La quantità da ordinare, in tonnellate.
 */
int quantita_da_ordinare(Silos s) {
    return s.capacita - s.livello;
}

/**
 * @brief Lancia un'allerta per ogni silos sotto la soglia critica e salva su file
 * l'elenco dei silos critici, con la quantità di grano da ordinare.
 * @param nomeFile Percorso del file da creare.
 * @param silos Vettore di silos.
 * @param n Numero di silos.
 * @param soglia Soglia critica, in percentuale di riempimento.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool lancia_alert(const char* nomeFile, const Silos silos[], int n, int soglia) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "SILOS SOTTO LA SOGLIA CRITICA DEL %d%%\n", soglia);
    int numCritici = 0;
    for (int i = 0; i < n; i++) {
        double percentuale = percentuale_riempimento(silos[i]);
        if (percentuale < soglia) {
            int daOrdinare = quantita_da_ordinare(silos[i]);
            fprintf(fp, "Silos %d: riempimento al %.1f%% (%d t su %d t). Ordinare %d t di grano.\n",
                    i + 1, percentuale, silos[i].livello, silos[i].capacita, daOrdinare);
            printf("Allerta: silos %d sotto la soglia critica (%.1f%%)\n", i + 1, percentuale);
            numCritici++;
        }
    }
    if (numCritici == 0) {
        fprintf(fp, "Nessun silos critico.\n");
        printf("Nessun silos sotto la soglia critica.\n");
    }
    fclose(fp);
    return true;
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    srand(time(NULL));

    int n = leggi_intero("Numero di silos: ", 1, MAX_SILOS);
    int soglia = leggi_intero("Soglia critica di riempimento (%): ", 1, 99);
    Silos silos[n];

    carica_silos(silos, n);
    if (!lancia_alert("silos.txt", silos, n, soglia)) {
        printf("Errore nell'apertura del file!\n");
        return 1;
    }
    printf("Elenco dei silos critici salvato su silos.txt\n");
    return 0;
}
