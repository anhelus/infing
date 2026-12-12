### Traccia
Si richiede di progettare il programma _"Libretto"_. Questo programma dovrà consentire l'inserimento delle informazioni relative alla carriera dello studente, calcolare la media e il voto di laurea, nonché l'esportazione in file di testo dell'intera carriera dello studente. Si ricorda che, nel computo del voto di laurea, devono essere esclusi i due voti più bassi. Per semplicità, si considerino tutti gli esami equivalenti a un numero comune di CFU.
#### Esercizio 1 – Diagramma di flusso
Definire, mediante Flowgorithm, un opportuno diagramma di flusso che consenta di caricare un vettore di voti validi. Si mostrino quindi a schermo tutti i voti, tranne i due più bassi. Si organizzi il programma in base alle funzioni e/o alle procedure pertinenti, fornendo un feedback opportuno all'utente.
#### Esercizio 2 – Programmazione
Si implementino le funzionalità di calcolo del voto di laurea in linguaggio C, secondo le opportune funzioni e procedure **_generalizzabili_**. Si tenga a mente l'interazione con l'utente, verificando la correttezza del programma. Si testi inoltre la validità dello stesso creando un file di testo chiamato _libretto.txt_, contenente le seguenti informazioni:

**Carriera  
Materia 1: 23  
Materia 2: 26  
Materia 3: 28  
Materia 4: 21  
Materia 5: 22  
Materia 6: 18  
Materia 7: 18  
Media: 24  
Voto di laurea: 88**
### Soluzione
In questo caso, è opportuno partire dall'analisi della traccia, che ci chiede di costruire un programma che sia in grado di gestire la carriera di uno studente e, di conseguenza, un insieme di voti. Dovremo porre particolare attenzione a tre aspetti:
1. Ogni voto dovrà essere compreso tra 18 e 30, per cui dovremo verificare la correttezza dello stesso.
2. Dovremo escludere i due voti più bassi.
3. Dovremo calcolare la media tenendo conto dei due esami esclusi.

Potremo quindi utilizzare un ciclo `do-while` per verificare la correttezza del voto, ordinare i voti escludendo i due più bassi, e calcolare la media considerando non `N` voti, bensì `N-2`. Ne consegue che gli esami inseriti dovranno essere almeno tre.
#### Esercizio 1
Una possibile logica per il diagramma di flusso è la seguente.
##### Funzione principale
* Dichiara un intero $N$ (numero esami).
* Dichiara un vettore `Voti[N]`.
* Chiama `caricaVoti(Voti, N)`.
* Chiama `ordinaVoti(Voti, N)`.
* Chiama `mostraVotiFiltrati(Voti, N)`.
##### Funzione `caricaVoti(Integer Array V, Integer N)`
* Ciclo `For i = 0 to N-1`:
	* Ciclo `Do`: Input `V[i]` mentre `V[i] < 18` o `V[i] > 30`.
##### Funzione `ordinaVoti(Integer Array V, Integer N)`
* Implementa un algoritmo semplice (es. Bubble Sort) per ordinare dal più piccolo al più grande.
##### Funzione `mostraVotiFiltrati(Integer Array V, Integer N)`
* Ciclo `For i = 2 to N-1` (partendo dall'indice 2 escludiamo i primi due):
	* Output `V[i]`.
#### Esercizio 2
##### Soluzione A (più semplice)
La prima soluzione prevede di utilizzare un vettore di interi che contenga tutti i voti. Definiamo per prima cosa alcune costanti, così da non disseminare il codice di valori "magici":

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define VOTO_MIN 18      // Voto minimo valido
#define VOTO_MAX 30      // Voto massimo valido
#define VOTI_ESCLUSI 2   // Numero di voti più bassi da escludere dal calcolo
#define MAX_ESAMI 40     // Numero massimo di esami gestibili
```

Per leggere i voti useremo la funzione `leggi_intero` (assieme a `svuota_buffer`) già vista nell'Esercitazione 1, che ripete la richiesta finché il valore non è compreso nell'intervallo indicato. Il caricamento dei voti diventa quindi:

```c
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
```

Per ordinare i voti useremo il solito algoritmo di selection sort. Tuttavia, la traccia ci chiede di esportare la carriera nell'ordine in cui gli esami sono stati inseriti: ordineremo quindi una *copia* del vettore originale.

```c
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
```

```c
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
```

Una volta ordinati i voti, quelli da escludere saranno i primi due. Possiamo quindi mostrare a schermo i voti considerati e calcolarne la media, facendo particolare attenzione al fatto che stiamo usando dei valori decimali.

```c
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
```

```c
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
```

Potremo quindi calcolare il voto di laurea con la seguente funzione:

```c
/**
 * @brief Calcola il voto di laurea, in centodecimi, a partire dalla media in trentesimi.
 * @param media Media dei voti, in trentesimi.
 * @return Il voto di laurea, in centodecimi.
 */
double calcola_voto_laurea(double media) {
    return (media * 110.0) / 30.0;
}
```

Infine, la funzione di esportazione restituisce un valore booleano che indica se il file è stato scritto correttamente, lasciando al chiamante la gestione dell'errore:

```c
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
```

A questo punto potremo implementare il nostro `main` come segue.

```c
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
```

Il codice completo è disponibile nel file `esercitazione_2_base.c`.
##### Soluzione B (più complessa)
Quest'implementazione è più generalizzabile, ed include la possibilità di gestire i nomi delle materie. Per farlo, utilizzeremo un'apposita `struct`:

```c
/**
 * @brief Esame sostenuto: nome della materia e voto conseguito.
 */
typedef struct {
    char nome[MAX_NOME];
    int voto;
} Esame;
```

Per leggere il nome di una materia non possiamo usare `scanf("%s", ...)`, che si fermerebbe al primo spazio (ad esempio, leggerebbe soltanto `Analisi` da `Analisi I`). Useremo quindi `fgets`, che legge l'intera riga, compreso il carattere di a capo finale, che dovremo rimuovere:

```c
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
```

```c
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
```

La funzione di ordinamento dovrà tenere conto della nuova struttura dati, confrontando il campo `voto`:

```c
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
```

Le funzioni `mostra_esami_filtrati`, `calcola_media` ed `esporta_libretto` sono analoghe a quelle della Soluzione A, ma lavorano su vettori di tipo `Esame`. Il `main` risultante sarà quindi:

```c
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
```

Il codice completo è disponibile nel file `esercitazione_2_advanced.c`.
