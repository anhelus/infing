#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_PILOTI 30     // Numero massimo di piloti
#define TEMPO_BASE 80     // Tempo minimo sul giro generato, in secondi
#define INTERVALLO 10     // Ampiezza dell'intervallo dei tempi generati, in secondi

/**
 * @brief Pilota in qualifica: numero identificativo e miglior tempo sul giro.
 *
 * Teniamo insieme numero e tempo così che, dopo l'ordinamento,
 * ogni tempo resti associato al pilota che lo ha registrato.
 */
typedef struct {
    int numero;
    double tempo;   // Tempo sul giro, in secondi (con millesimi)
} Pilota;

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
 * @brief Genera in modo casuale i tempi sul giro dei piloti.
 *
 * Si genera un numero intero di millisecondi in [0, INTERVALLO * 1000) e lo si divide
 * per 1000, ottenendo tempi compresi tra TEMPO_BASE e TEMPO_BASE + INTERVALLO - 0.001 secondi.
 *
 * @param piloti Vettore di piloti da caricare.
 * @param n Numero di piloti.
 */
void genera_tempi(Pilota piloti[], int n) {
    for (int i = 0; i < n; i++) {
        piloti[i].numero = i + 1;
        piloti[i].tempo = TEMPO_BASE + (rand() % (INTERVALLO * 1000)) / 1000.0;
    }
}

/**
 * @brief Ordina i piloti per tempo crescente mediante selection sort.
 * @param piloti Vettore di piloti da ordinare (modificato sul posto).
 * @param n Numero di piloti.
 */
void ordina_classifica(Pilota piloti[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (piloti[j].tempo < piloti[minIdx].tempo) {
                minIdx = j;
            }
        }
        Pilota tmp = piloti[minIdx];
        piloti[minIdx] = piloti[i];
        piloti[i] = tmp;
    }
}

/**
 * @brief Mostra a schermo la classifica dei tempi.
 * @param piloti Piloti ordinati per tempo crescente.
 * @param n Numero di piloti.
 */
void mostra_classifica(const Pilota piloti[], int n) {
    printf("CLASSIFICA QUALIFICHE\n");
    for (int i = 0; i < n; i++) {
        printf("%2d. Pilota %2d\t%.3f s\n", i + 1, piloti[i].numero, piloti[i].tempo);
    }
}

/**
 * @brief Salva su file il tempo della pole position e il distacco di ogni altro pilota.
 * @param nomeFile Percorso del file da creare.
 * @param piloti Piloti ordinati per tempo crescente.
 * @param n Numero di piloti.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool salva_distacchi(const char* nomeFile, const Pilota piloti[], int n) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    // Il primo dopo l'ordinamento è in pole position
    double tempoPole = piloti[0].tempo;
    fprintf(fp, "REPORT DISTACCHI (Pole Position: Pilota %d, %.3f s)\n", piloti[0].numero, tempoPole);
    for (int i = 1; i < n; i++) {
        double distacco = piloti[i].tempo - tempoPole;
        fprintf(fp, "%2d. Pilota %2d: +%.3f s\n", i + 1, piloti[i].numero, distacco);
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

    int n = leggi_intero("Numero di piloti in qualifica: ", 1, MAX_PILOTI);
    Pilota piloti[n];

    genera_tempi(piloti, n);
    ordina_classifica(piloti, n);
    mostra_classifica(piloti, n);

    if (!salva_distacchi("qualifiche.txt", piloti, n)) {
        printf("Errore nell'apertura del file!\n");
        return 1;
    }
    printf("Distacchi salvati su qualifiche.txt\n");
    return 0;
}
