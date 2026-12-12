#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>

#define MAX_DIMENSIONE 100   // Dimensione massima ammessa per i vettori
#define VALORE_MAX 100       // I valori generati sono compresi in [0, VALORE_MAX)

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
 * @brief Carica un vettore con valori casuali, tutti pari o tutti dispari.
 *
 * Il valore viene rigenerato finché la sua parità non coincide con quella richiesta:
 * la condizione (v[i] % 2 == 0) deve essere uguale al flag pari.
 *
 * @param v Vettore da caricare.
 * @param n Numero di elementi del vettore.
 * @param pari true per caricare valori pari, false per valori dispari.
 */
void carica_vettore(int v[], int n, bool pari) {
    for (int i = 0; i < n; i++) {
        do {
            v[i] = rand() % VALORE_MAX;
        } while ((v[i] % 2 == 0) != pari);
    }
}

/**
 * @brief Verifica che tutti gli elementi di un vettore abbiano la parità richiesta.
 * @param v Vettore da verificare.
 * @param n Numero di elementi del vettore.
 * @param pari true per verificare che siano tutti pari, false che siano tutti dispari.
 * @return true se tutti gli elementi rispettano la parità richiesta, false altrimenti.
 */
bool verifica_parita(const int v[], int n, bool pari) {
    for (int i = 0; i < n; i++) {
        if ((v[i] % 2 == 0) != pari) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Somma due vettori elemento per elemento.
 * @param a Primo vettore.
 * @param b Secondo vettore.
 * @param somma Vettore in cui salvare il risultato (somma[i] = a[i] + b[i]).
 * @param n Numero di elementi dei vettori.
 */
void somma_vettori(const int a[], const int b[], int somma[], int n) {
    for (int i = 0; i < n; i++) {
        somma[i] = a[i] + b[i];
    }
}

/**
 * @brief Individua il minimo di un vettore mediante un ciclo.
 * @param v Vettore da analizzare (almeno un elemento).
 * @param n Numero di elementi del vettore.
 * @return Il valore minimo.
 */
int trova_min(const int v[], int n) {
    int minimo = v[0];
    for (int i = 1; i < n; i++) {
        if (v[i] < minimo) {
            minimo = v[i];
        }
    }
    return minimo;
}

/**
 * @brief Individua il massimo di un vettore mediante un ciclo.
 * @param v Vettore da analizzare (almeno un elemento).
 * @param n Numero di elementi del vettore.
 * @return Il valore massimo.
 */
int trova_max(const int v[], int n) {
    int massimo = v[0];
    for (int i = 1; i < n; i++) {
        if (v[i] > massimo) {
            massimo = v[i];
        }
    }
    return massimo;
}

/**
 * @brief Stampa a schermo un vettore, preceduto dal suo nome.
 * @param nome Nome del vettore.
 * @param v Vettore da stampare.
 * @param n Numero di elementi del vettore.
 */
void stampa_vettore(const char* nome, const int v[], int n) {
    printf("%s = [", nome);
    for (int i = 0; i < n; i++) {
        printf("%d", v[i]);
        if (i < n - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

/**
 * @brief Ordina un vettore in modo crescente mediante selection sort.
 * @param v Vettore da ordinare (modificato sul posto).
 * @param n Numero di elementi del vettore.
 */
void selection_sort(int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (v[j] < v[minIdx]) {
                minIdx = j;
            }
        }
        int tmp = v[minIdx];
        v[minIdx] = v[i];
        v[i] = tmp;
    }
}

/**
 * @brief Ricerca binaria di un valore in un vettore ordinato in modo crescente.
 * @param v Vettore ordinato in cui cercare.
 * @param n Numero di elementi del vettore.
 * @param k Valore da cercare.
 * @return true se k è presente nel vettore, false altrimenti.
 */
bool binary_search(const int v[], int n, int k) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int medium = (low + high) / 2;
        if (v[medium] == k) {
            return true;
        } else if (k < v[medium]) {
            high = medium - 1;
        } else {
            low = medium + 1;
        }
    }
    return false;
}

/**
 * @brief Punto di ingresso del programma.
 *
 * Esercizio 1: carica un vettore di pari e uno di dispari, ne calcola la somma
 * e individua minimo e massimo del vettore somma mediante cicli.
 * Esercizio 2: ordina il vettore somma, ne ricava minimo e massimo senza cicli
 * e ricerca un valore k inserito dall'utente.
 *
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    srand(time(NULL));

    int n = leggi_intero("Inserire la dimensione N dei vettori: ", 1, MAX_DIMENSIONE);
    int vettorePari[MAX_DIMENSIONE];
    int vettoreDispari[MAX_DIMENSIONE];
    int vettoreSomma[MAX_DIMENSIONE] = {0};

    // Esercizio 1.1: caricamento senza input da parte dell'utente e verifica
    carica_vettore(vettorePari, n, true);
    carica_vettore(vettoreDispari, n, false);
    stampa_vettore("Pari", vettorePari, n);
    stampa_vettore("Dispari", vettoreDispari, n);
    if (verifica_parita(vettorePari, n, true) && verifica_parita(vettoreDispari, n, false)) {
        printf("Verifica superata: il primo vettore contiene solo pari, il secondo solo dispari.\n");
    } else {
        printf("Verifica fallita: i vettori non rispettano la parita' richiesta.\n");
    }

    // Esercizio 1.2: minimo e massimo del vettore somma, mediante cicli
    somma_vettori(vettorePari, vettoreDispari, vettoreSomma, n);
    stampa_vettore("Somma", vettoreSomma, n);
    int minCiclo = trova_min(vettoreSomma, n);
    int maxCiclo = trova_max(vettoreSomma, n);
    printf("Minimo (con ciclo): %d\n", minCiclo);
    printf("Massimo (con ciclo): %d\n", maxCiclo);

    // Esercizio 2.1: ordinamento del vettore somma
    selection_sort(vettoreSomma, n);
    stampa_vettore("Somma ordinato", vettoreSomma, n);

    // Esercizio 2.2: in un vettore ordinato, minimo e massimo sono il primo e l'ultimo elemento
    int minOrdinato = vettoreSomma[0];
    int maxOrdinato = vettoreSomma[n - 1];
    printf("Minimo (senza ciclo): %d\n", minOrdinato);
    printf("Massimo (senza ciclo): %d\n", maxOrdinato);
    if (minOrdinato == minCiclo && maxOrdinato == maxCiclo) {
        printf("I risultati coincidono con quelli dell'esercizio 1.\n");
    } else {
        printf("Attenzione: i risultati non coincidono con quelli dell'esercizio 1!\n");
    }

    // Esercizio 2.3: ricerca del valore k (il vettore è ordinato, per cui usiamo la ricerca binaria)
    int k = leggi_intero("Inserire il valore k da cercare nel vettore: ", INT_MIN, INT_MAX);
    if (binary_search(vettoreSomma, n, k)) {
        printf("Il valore %d e' presente nel vettore.\n", k);
    } else {
        printf("Il valore %d non e' presente nel vettore.\n", k);
    }
    return 0;
}
