### Traccia
#### Esercizio 1 – Diagramma di flusso
Definire gli appositi diagrammi di flusso per soddisfare le seguenti richieste.
1. Caricare due vettori di dimensione _N_. Verificare che tutti gli elementi del primo vettore siano pari, mentre quelli del secondo siano dispari. Il caricamento deve avvenire senza alcun input da parte dell'utente.
2. Si individuino il minimo e il massimo del vettore risultante dalla somma, elemento per elemento, dei due vettori caricati al punto 1.
#### Esercizio 2 – Programmazione
Si consideri il vettore somma ottenuto al punto 2 dell'Esercizio 1.
1. Ordinare il vettore in ordine crescente.
2. Replicare il risultato ottenuto al punto 2 dell'Esercizio 1 senza utilizzare strutture di tipo iterativo.
3. Verificare che un certo valore `k`, inserito dall'utente, sia presente nel vettore ordinato al punto 1.

Si implementino le funzionalità esposte nella traccia in linguaggio C, secondo le opportune funzioni e procedure **_generalizzabili_**. Si tenga a mente l'interazione con l'utente, verificando la correttezza del programma.
### Soluzione
#### Esercizio 1
Concentriamoci in primis sul diagramma di flusso, per poi passare ad implementare il programma in C.

Il punto 1 ci chiede di caricare due vettori, entrambi di dimensione _N_. Per farlo, è *fortemente consigliato* definire una funzione, che potremo chiamare `caricaVettore`, che ci permetterà di caricare un vettore *arbitrario*. Ovviamente, potremmo tranquillamente creare due diverse funzioni, o scrivere il tutto all'interno dello script principale; tuttavia, seppur funzionante, questa scelta andrebbe contro i principi della programmazione modulare, aumentando la ripetizione di codice ed il rischio di errori, per cui è da evitare.

Per creare la funzione `caricaVettore`, dovremo creare una nuova funzione in Flowgorithm. Come parametri, ricordiamo che il programma non ha una funzione nativa per determinare la lunghezza di un vettore, per cui dovremo passare il vettore `V` e la sua lunghezza `N`. La procedura di caricamento dovrà inoltre avere un flag per indicare se il valore caricato deve essere pari o dispari. Dovremo quindi generare un numero pari quando il flag sarà a `true`, e un numero dispari quando il flag sarà a `false`. Per verificare che il numero generato sia pari o dispari, dovremo valutare che il resto della divisione del numero per 2 sia pari a zero. Date quindi queste due condizioni (ovvero il valore della variabile `flag` e quello di `V[i] % 2 == 0`) potremo stilare una tabella delle verità con la funzione attesa, come di seguito.

| `flag` | `V[i] % 2 == 0` | Risultato |
| ------ | --------------- | --------- |
| True   | True            | True      |
| True   | False           | False     |
| False  | True            | False     |
| False  | False           | True      |

Appare quindi evidente che il risultato sarà *true* quando `flag == (V[i] % 2 == 0)`, e *false* altrimenti. Inserendo la condizione opposta (ovvero `flag != (V[i] % 2 == 0)`) nella verifica di un ciclo `do-while`, il valore verrà rigenerato finché non avrà la parità richiesta: abbiamo quindi a disposizione tutto ciò che serve per implementare la funzione desiderata.

La funzione di somma dei vettori sarà molto semplice, e dovrà accettare in ingresso tre vettori, ovvero i due precedentemente creati, più un terzo che farà da placeholder per la somma, e consisterà in un ciclo `for` che sommerà gli elementi uno ad uno fino al raggiungimento del risultato finale. In modo simile, sarà possibile implementare le funzioni per individuare il minimo ed il massimo del vettore somma.
#### Esercizio 2
Il secondo esercizio lavora sul vettore somma, per cui dovremo per prima cosa riportare in C la logica del diagramma di flusso.

Partiamo da una coppia di funzioni di utilità, che riutilizzeremo in tutte le esercitazioni, per leggere da tastiera un intero compreso in un certo intervallo. La funzione `scanf` restituisce il numero di valori letti correttamente: se l'utente inserisce qualcosa che non è un numero, il valore restituito sarà `0`, e dovremo svuotare il buffer di input prima di ripetere la richiesta (altrimenti `scanf` continuerebbe a leggere gli stessi caratteri non validi).

```c
/**
 * @brief Svuota il buffer di input fino al termine della riga corrente.
 */
void svuota_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
```

```c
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
```

Possiamo quindi tradurre la funzione `caricaVettore` del diagramma di flusso, sfruttando la condizione individuata con la tabella delle verità. Per completezza, definiamo anche una funzione che verifichi a posteriori la parità degli elementi del vettore.

```c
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
```

```c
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
```

Le funzioni di somma e di ricerca del minimo e del massimo mediante ciclo sono una traduzione diretta del diagramma di flusso. Notiamo l'uso di `const` sui vettori che vengono soltanto letti: in questo modo, il compilatore ci segnalerà ogni tentativo di modificarli per errore.

```c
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
```

```c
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
```

```c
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
```

Dovremo quindi implementare una funzione per l'ordinamento. Dato che la traccia non specifica alcun algoritmo, usiamo il selection sort:

```c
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
```

Una volta ordinato il vettore, minimo e massimo saranno il primo e l'ultimo elemento, rispettivamente: per individuarli, quindi, non è necessario alcun ciclo.

L'ultima parte prevede l'implementazione di una funzione di ricerca per individuare il valore `k` all'interno del vettore. La traccia non specifica l'algoritmo da utilizzare ma, dato che il vettore è già ordinato, possiamo usare la ricerca binaria, più efficiente di quella lineare:

```c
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
```

Terminiamo inserendo il tutto all'interno del nostro `main`. La dimensione dei vettori è scelta dall'utente, entro il limite `MAX_DIMENSIONE` definito all'inizio del file:

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>

#define MAX_DIMENSIONE 100   // Dimensione massima ammessa per i vettori
#define VALORE_MAX 100       // I valori generati sono compresi in [0, VALORE_MAX)
```

```c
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
```

Il codice completo è disponibile nel file `esercitazione_1.c`.
