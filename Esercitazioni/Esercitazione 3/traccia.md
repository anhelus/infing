### Traccia
Un gruppo di _N_ amici si reca al ristorante e, una volta terminato il pasto, decide di utilizzare il programma "_Sparticonto_", comunemente usato dai giovani d'oggi per dividere in parti eguali il conto.
#### Esercizio 1 – Diagramma di flusso
Definire, mediante Flowgorithm, un opportuno diagramma di flusso che consenta di caricare il costo di ogni singola pietanza o bevanda consumata. Si organizzi il programma in base alle funzioni e/o alle procedure pertinenti.
#### Esercizio 2 – Programmazione
Dato l'elenco dei costi delle pietanze caricate, si implementi la funzionalità di suddivisione del conto in C, utilizzando le opportune funzioni e procedure **_generalizzabili_**. Si testi la validità del programma creando un file di testo chiamato _conto.txt_, contenente le seguenti informazioni:

**Consumazione  
Pietanza 1 15 €  
Pietanza 2 12 €  
Pietanza 3 8 €  
Pietanza 4 6 €  
Pietanza 5 2 €  
Pietanza 6 3 €  
A testa: 15.33 €**
### Soluzione
Partiamo anche in questo caso dall'analisi del problema. Dovremo dividere un conto e, per farlo, avremo bisogno di:
1. Conoscere il numero di amici ($N$).
2. Acquisire i prezzi delle singole pietanze.
3. Sommare i costi per ottenere il conto.
4. Dividere il totale per $N$.
#### Esercizio 1
Partiamo dal primo esercizio; una possibile struttura è la seguente:
##### Funzione principale
- Definisci due interi `numAmici` e `numPietanze`, da leggere mediante input utente.
- Definisci un vettore `prezzi`. Questo deve essere caricato in maniera casuale, verificando che i prezzi siano maggiori di zero mediante la funzione `caricaPietanze(prezzi, numPietanze)`.
##### Funzione `caricaPietanze`
* Ciclo `For i = 0 to numPietanze - 1`:
	* Generazione casuale di `prezzi[i]`.
	* Verifica in un `do-while` che il prezzo sia maggiore di zero.
#### Esercizio 2
Nella soluzione C leggeremo numero di amici e di pietanze mediante la funzione `leggi_intero` già vista nell'Esercitazione 1. Per i prezzi, invece, offriremo due modalità di caricamento: quella *manuale*, che ci permette di riprodurre esattamente l'esempio della traccia, e quella *casuale*, che riprende la logica del diagramma di flusso. Per semplicità, i prezzi sono espressi in euro interi.

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_AMICI 50       // Numero massimo di amici
#define MAX_PIETANZE 100   // Numero massimo di pietanze
#define PREZZO_MAX 50      // Prezzo massimo di una pietanza, in euro
```

```c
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
```

```c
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
```

Calcoliamo quindi il totale e la quota individuale. Attenzione: dato che sia il totale sia il numero di amici sono interi, senza il cast a `double` la divisione verrebbe troncata (46 / 3 darebbe 15, e non 15.33).

```c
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
```

```c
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
```

Infine, la funzione che genera il file:

```c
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
```

Il `main` sarà quindi il seguente:

```c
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
```

Il codice completo è disponibile nel file `esercitazione_3.c`.
