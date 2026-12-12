### Traccia
Un braccio robotico può muoversi soltanto di angoli multipli di $\frac{\pi}{4}$. Si progetti un sistema che selezioni in maniera casuale uno dei possibili valori di rotazione, ed invii i valori per la fase di movimentazione e di ritorno alla posizione originaria.
#### Esercizio 1 – Diagramma di flusso
Definire un apposito diagramma di flusso che permetta di caricare tutti i possibili angoli di movimentazione del braccio.
#### Esercizio 2 – Programmazione
Si definisca un programma in grado di rispettare i requisiti posti dalla traccia.
### Soluzione
I punti da considerare per la risoluzione di questa traccia sono i seguenti.
1. I multipli di $\frac{\pi}{4}$ (ovvero di 45 gradi) in un giro completo sono 8: 0, 45, 90, ..., 315 gradi. Attenzione: 360 gradi coincide con 0, per cui non va considerato come uno stato a sé!
2. Per ogni movimento, scegliamo in maniera casuale uno degli angoli possibili.
3. Il movimento di ritorno è la rotazione opposta a quella di andata, che riporta il braccio nella posizione originaria.
#### Esercizio 2
Definiamo per prima cosa le costanti del problema:

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_STATI 8         // Angoli possibili: 0, 45, ..., 315 gradi (360 coincide con 0)
#define PASSO_GRADI 45      // pi/4 radianti, espressi in gradi
#define MAX_MOVIMENTI 100   // Numero massimo di movimenti da simulare
```

Il caricamento degli angoli possibili avanza con un passo di 45 gradi. Passiamo la dimensione del vettore come parametro, così che la funzione resti generalizzabile:

```c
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
```

```c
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
```

Per ogni movimento, scegliamo quindi un indice casuale nel vettore degli stati, calcolando contestualmente la rotazione di ritorno:

```c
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
```

L'invio dei valori al braccio è simulato mostrandoli a schermo; gli stessi valori vengono poi salvati in un file di log.

```c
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
```

```c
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
```

Il `main` sarà quindi il seguente; il numero di movimenti è scelto dall'utente mediante la funzione `leggi_intero` vista nell'Esercitazione 1.

```c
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
```

Il codice completo è disponibile nel file `esercitazione_8.c`.
