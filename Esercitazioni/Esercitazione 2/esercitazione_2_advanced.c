#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define VOTO_MIN 18      // Voto minimo valido
#define VOTO_MAX 30      // Voto massimo valido
#define VOTI_ESCLUSI 2   // Numero di voti più bassi da escludere dal calcolo
#define MAX_ESAMI 40     // Numero massimo di esami gestibili
#define MAX_NOME 50      // Lunghezza massima del nome di una materia

/**
 * @brief Esame sostenuto: nome della materia e voto conseguito.
 */
typedef struct {
    char nome[MAX_NOME];
    int voto;
} Esame;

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
 * @brief Legge da tastiera una riga di testo (spazi compresi).
 *
 * Se l'utente non inserisce nulla, viene usato il testo predefinito.
 *
 * @param messaggio Messaggio da mostrare all'utente.
 * @param testo Buffer in cui salvare il testo letto.
 * @param dimensione Dimensione del buffer.
 * @param predefinito Testo da usare se la riga è vuota.
 */
void leggi_testo(const char* messaggio, char testo[], int dimensione, const char* predefinito) {
    printf("%s", messaggio);
    if (fgets(testo, dimensione, stdin) == NULL) {
        printf("\nInput terminato inaspettatamente.\n");
        exit(1);
    }
    if (strchr(testo, '\n') == NULL) {
        // Riga più lunga del buffer: scartiamo i caratteri in eccesso
        svuota_buffer();
    }
    testo[strcspn(testo, "\n")] = '\0';
    if (strlen(testo) == 0) {
        strncpy(testo, predefinito, dimensione - 1);
        testo[dimensione - 1] = '\0';
    }
}

/**
 * @brief Carica da tastiera nome e voto di ciascun esame.
 * @param libretto Vettore in cui salvare gli esami.
 * @param n Numero di esami.
 */
void carica_esami(Esame libretto[], int n) {
    char messaggio[128];
    char predefinito[MAX_NOME];
    for (int i = 0; i < n; i++) {
        snprintf(predefinito, sizeof(predefinito), "Materia %d", i + 1);
        snprintf(messaggio, sizeof(messaggio), "Nome dell'esame %d (invio per \"%s\"): ", i + 1, predefinito);
        leggi_testo(messaggio, libretto[i].nome, MAX_NOME, predefinito);
        snprintf(messaggio, sizeof(messaggio), "Voto di %s: ", libretto[i].nome);
        libretto[i].voto = leggi_intero(messaggio, VOTO_MIN, VOTO_MAX);
    }
}

/**
 * @brief Ordina gli esami per voto crescente mediante selection sort.
 * @param libretto Vettore di esami da ordinare (modificato sul posto).
 * @param n Numero di esami.
 */
void ordina_esami(Esame libretto[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (libretto[j].voto < libretto[minIdx].voto) {
                minIdx = j;
            }
        }
        // Le struct si possono copiare direttamente con l'assegnazione
        Esame tmp = libretto[minIdx];
        libretto[minIdx] = libretto[i];
        libretto[i] = tmp;
    }
}

/**
 * @brief Mostra a schermo gli esami, esclusi i VOTI_ESCLUSI con voto più basso.
 * @param esamiOrdinati Esami ordinati per voto crescente.
 * @param n Numero di esami.
 */
void mostra_esami_filtrati(const Esame esamiOrdinati[], int n) {
    printf("Esami considerati (esclusi i %d con voto piu' basso):\n", VOTI_ESCLUSI);
    for (int i = VOTI_ESCLUSI; i < n; i++) {
        printf("  %s: %d\n", esamiOrdinati[i].nome, esamiOrdinati[i].voto);
    }
}

/**
 * @brief Calcola la media dei voti, esclusi i VOTI_ESCLUSI più bassi.
 *
 * Tutti gli esami valgono lo stesso numero di CFU, per cui la media è aritmetica.
 *
 * @param esamiOrdinati Esami ordinati per voto crescente.
 * @param n Numero di esami (maggiore di VOTI_ESCLUSI).
 * @return La media dei voti considerati.
 */
double calcola_media(const Esame esamiOrdinati[], int n) {
    double somma = 0;
    for (int i = VOTI_ESCLUSI; i < n; i++) {
        somma += esamiOrdinati[i].voto;
    }
    return somma / (n - VOTI_ESCLUSI);
}

/**
 * @brief Calcola il voto di laurea, in centodecimi, a partire dalla media in trentesimi.
 * @param media Media dei voti, in trentesimi.
 * @return Il voto di laurea, in centodecimi.
 */
double calcola_voto_laurea(double media) {
    return (media * 110.0) / 30.0;
}

/**
 * @brief Esporta su file la carriera dello studente, con media e voto di laurea.
 * @param nomeFile Percorso del file da creare.
 * @param libretto Esami nell'ordine in cui sono stati inseriti.
 * @param n Numero di esami.
 * @param media Media calcolata.
 * @param votoLaurea Voto di laurea calcolato.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool esporta_libretto(const char* nomeFile, const Esame libretto[], int n, double media, double votoLaurea) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "Carriera\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s:\t\t%d\n", libretto[i].nome, libretto[i].voto);
    }
    fprintf(fp, "Media:\t\t\t%.0f\n", media);
    fprintf(fp, "Voto di laurea:\t%.0f\n", votoLaurea);
    fclose(fp);
    return true;
}

/**
 * @brief Punto di ingresso del programma "Libretto" (versione con struct).
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    int n = leggi_intero("Numero di esami sostenuti: ", VOTI_ESCLUSI + 1, MAX_ESAMI);
    Esame libretto[n];
    Esame esamiOrdinati[n];

    carica_esami(libretto, n);

    // Ordiniamo una copia, così da esportare gli esami nell'ordine di inserimento
    for (int i = 0; i < n; i++) {
        esamiOrdinati[i] = libretto[i];
    }
    ordina_esami(esamiOrdinati, n);
    mostra_esami_filtrati(esamiOrdinati, n);

    double media = calcola_media(esamiOrdinati, n);
    double votoLaurea = calcola_voto_laurea(media);
    printf("Media: %.2f\n", media);
    printf("Voto di laurea: %.0f\n", votoLaurea);

    if (!esporta_libretto("libretto.txt", libretto, n, media, votoLaurea)) {
        printf("Errore nell'apertura del file!\n");
        return 1;
    }
    printf("Carriera esportata su libretto.txt\n");
    return 0;
}
