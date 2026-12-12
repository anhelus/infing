#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_STATI 8         // Angoli possibili: 0, 45, ..., 315 gradi (360 coincide con 0)
#define PASSO_GRADI 45      // pi/4 radianti, espressi in gradi
#define MAX_MOVIMENTI 100   // Numero massimo di movimenti da simulare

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
 * @brief Carica tutti i possibili angoli di rotazione del braccio, multipli di pi/4.
 * @param stati Vettore in cui salvare gli angoli, in gradi.
 * @param numStati Numero di angoli possibili.
 */
void imposta_angoli_possibili(int stati[], int numStati) {
    for (int k = 0; k < numStati; k++) {
        stati[k] = k * PASSO_GRADI;
    }
}

/**
 * @brief Mostra a schermo gli angoli possibili, in gradi e come multipli di pi/4.
 * @param stati Angoli possibili, in gradi.
 * @param numStati Numero di angoli possibili.
 */
void mostra_angoli_possibili(const int stati[], int numStati) {
    printf("Angoli possibili:\n");
    for (int k = 0; k < numStati; k++) {
        printf("  %3d gradi (%d * pi/4 rad)\n", stati[k], stati[k] / PASSO_GRADI);
    }
}

/**
 * @brief Sceglie in modo casuale le rotazioni del braccio e calcola quelle di ritorno.
 *
 * La rotazione di ritorno è opposta a quella di andata, così da riportare
 * il braccio nella posizione originaria.
 *
 * @param stati Angoli possibili, in gradi.
 * @param numStati Numero di angoli possibili.
 * @param andata Vettore in cui salvare le rotazioni di andata, in gradi.
 * @param ritorno Vettore in cui salvare le rotazioni di ritorno, in gradi.
 * @param n Numero di movimenti.
 */
void pianifica_movimenti(const int stati[], int numStati, int andata[], int ritorno[], int n) {
    for (int i = 0; i < n; i++) {
        int r = rand() % numStati;
        andata[i] = stati[r];
        ritorno[i] = -stati[r];
    }
}

/**
 * @brief Invia (mostra a schermo) i valori di movimentazione e ritorno.
 * @param andata Rotazioni di andata, in gradi.
 * @param ritorno Rotazioni di ritorno, in gradi.
 * @param n Numero di movimenti.
 */
void invia_movimenti(const int andata[], const int ritorno[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Invio movimento %d: andata %d gradi, ritorno %d gradi\n", i + 1, andata[i], ritorno[i]);
    }
}

/**
 * @brief Salva su file il log dei movimenti del braccio.
 * @param nomeFile Percorso del file da creare.
 * @param andata Rotazioni di andata, in gradi.
 * @param ritorno Rotazioni di ritorno, in gradi.
 * @param n Numero di movimenti.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool genera_report(const char* nomeFile, const int andata[], const int ritorno[], int n) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "LOG MOVIMENTAZIONE BRACCIO ROBOTICO\n\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "Movimento %d: Andata %d gradi | Ritorno %d gradi\n", i + 1, andata[i], ritorno[i]);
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

    int stati[NUM_STATI];
    imposta_angoli_possibili(stati, NUM_STATI);
    mostra_angoli_possibili(stati, NUM_STATI);

    int n = leggi_intero("Numero di movimenti da simulare: ", 1, MAX_MOVIMENTI);
    int andata[n];
    int ritorno[n];

    pianifica_movimenti(stati, NUM_STATI, andata, ritorno, n);
    invia_movimenti(andata, ritorno, n);

    if (!genera_report("robot.txt", andata, ritorno, n)) {
        printf("Errore nell'apertura del file!\n");
        return 1;
    }
    printf("Log salvato su robot.txt\n");
    return 0;
}
