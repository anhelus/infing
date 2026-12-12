#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define VOTO_MIN 18      // Voto minimo valido
#define VOTO_MAX 30      // Voto massimo valido
#define VOTI_ESCLUSI 2   // Numero di voti più bassi da escludere dal calcolo
#define MAX_ESAMI 40     // Numero massimo di esami gestibili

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
 * @brief Carica da tastiera i voti degli esami, verificando che siano validi.
 * @param voti Vettore in cui salvare i voti.
 * @param n Numero di esami.
 */
void carica_voti(int voti[], int n) {
    char messaggio[128];
    for (int i = 0; i < n; i++) {
        snprintf(messaggio, sizeof(messaggio), "Voto della materia %d: ", i + 1);
        voti[i] = leggi_intero(messaggio, VOTO_MIN, VOTO_MAX);
    }
}

/**
 * @brief Copia un vettore di interi in un altro.
 * @param sorgente Vettore da copiare.
 * @param destinazione Vettore in cui copiare.
 * @param n Numero di elementi da copiare.
 */
void copia_voti(const int sorgente[], int destinazione[], int n) {
    for (int i = 0; i < n; i++) {
        destinazione[i] = sorgente[i];
    }
}

/**
 * @brief Ordina i voti in modo crescente mediante selection sort.
 * @param voti Vettore da ordinare (modificato sul posto).
 * @param n Numero di voti.
 */
void ordina_voti(int voti[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (voti[j] < voti[minIdx]) {
                minIdx = j;
            }
        }
        int tmp = voti[minIdx];
        voti[minIdx] = voti[i];
        voti[i] = tmp;
    }
}

/**
 * @brief Mostra a schermo i voti, esclusi i VOTI_ESCLUSI più bassi.
 * @param votiOrdinati Voti ordinati in modo crescente.
 * @param n Numero di voti.
 */
void mostra_voti_filtrati(const int votiOrdinati[], int n) {
    printf("Voti considerati (esclusi i %d piu' bassi):", VOTI_ESCLUSI);
    for (int i = VOTI_ESCLUSI; i < n; i++) {
        printf(" %d", votiOrdinati[i]);
    }
    printf("\n");
}

/**
 * @brief Calcola la media dei voti, esclusi i VOTI_ESCLUSI più bassi.
 *
 * Tutti gli esami valgono lo stesso numero di CFU, per cui la media è aritmetica.
 *
 * @param votiOrdinati Voti ordinati in modo crescente.
 * @param n Numero di voti (maggiore di VOTI_ESCLUSI).
 * @return La media dei voti considerati.
 */
double calcola_media(const int votiOrdinati[], int n) {
    double somma = 0;
    // Partiamo dall'indice VOTI_ESCLUSI per saltare i voti più bassi
    for (int i = VOTI_ESCLUSI; i < n; i++) {
        somma += votiOrdinati[i];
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
 * @param voti Voti nell'ordine in cui sono stati inseriti.
 * @param n Numero di voti.
 * @param media Media calcolata.
 * @param votoLaurea Voto di laurea calcolato.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool esporta_libretto(const char* nomeFile, const int voti[], int n, double media, double votoLaurea) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "Carriera\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "Materia %d:\t\t%d\n", i + 1, voti[i]);
    }
    fprintf(fp, "Media:\t\t\t%.0f\n", media);
    fprintf(fp, "Voto di laurea:\t%.0f\n", votoLaurea);
    fclose(fp);
    return true;
}

/**
 * @brief Punto di ingresso del programma "Libretto".
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    // Servono più esami di quelli da escludere, altrimenti la media non è definita
    int n = leggi_intero("Numero di esami sostenuti: ", VOTI_ESCLUSI + 1, MAX_ESAMI);
    int voti[n];
    int votiOrdinati[n];

    carica_voti(voti, n);

    // Ordiniamo una copia, così da esportare i voti nell'ordine di inserimento
    copia_voti(voti, votiOrdinati, n);
    ordina_voti(votiOrdinati, n);
    mostra_voti_filtrati(votiOrdinati, n);

    double media = calcola_media(votiOrdinati, n);
    double votoLaurea = calcola_voto_laurea(media);
    printf("Media: %.2f\n", media);
    printf("Voto di laurea: %.0f\n", votoLaurea);

    if (!esporta_libretto("libretto.txt", voti, n, media, votoLaurea)) {
        printf("Errore nell'apertura del file!\n");
        return 1;
    }
    printf("Carriera esportata su libretto.txt\n");
    return 0;
}
