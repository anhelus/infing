### Traccia
Durante le qualifiche di un Gran Premio, vengono registrati i tempi sul giro di tutti i piloti, espressi in secondi e millisecondi. Si crei un software che determini il tempo della Pole Position e calcoli, per ognuno degli altri piloti, il distacco temporale dal primo.
#### Esercizio 1 – Diagramma di flusso
Definire un apposito diagramma di flusso per mostrare a schermo i diversi tempi opportunamente ordinati.
#### Esercizio 2 – Programmazione
Definire un programma C che sia in grado di mostrare la classifica e salvare i distacchi su un file `qualifiche.txt`.
### Soluzione
In questo caso è opportuno articolare la soluzione nei seguenti step.
1. Generare in maniera casuale $N$ valori. Questi dovranno avere una parte intera (compresa ad esempio tra $0$ e $100$), rappresentativa dei secondi, ed una decimale (compresa tra $0$ e $999$), rappresentativa dei millisecondi.
2. Per calcolare il distacco, andrà ordinato il vettore dei tempi, e calcolata la differenza tra ciascun pilota ed il primo classificato.
#### Esercizio 1
In questo caso, la generazione del vettore dei tempi può avvenire in diversi modi. Quello più semplice è probabilmente generare un numero casuale compreso tra 0 e 100*1000, e dividere poi per 1000, ottenendo un valore decimale rappresentativo di tempi che vanno da 0.000 a 99.999 secondi. Ovviamente, agendo sul numeratore della divisione (ed impostando ad esempio `random(M*1000)`) avremo tempi compresi tra 0 ed $(M-1).999$ secondi. La restante parte dell'implementazione è banale e demandata al lettore.
#### Esercizio 2
C'è un dettaglio a cui prestare attenzione: se ordinassimo un semplice vettore di tempi, perderemmo l'informazione su *quale* pilota ha fatto registrare ciascun tempo, e la classifica non avrebbe senso. Raggruppiamo quindi numero del pilota e tempo in un'apposita `struct`, così che durante l'ordinamento vengano spostati insieme:

```c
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
```

Per la generazione dei tempi seguiamo la logica dell'Esercizio 1, aggiungendo un tempo base così da ottenere valori realistici (ad esempio, tra 80 e 90 secondi):

```c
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
```

L'ordinamento è il solito selection sort, che confronta il campo `tempo` e scambia l'intera `struct`:

```c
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
```

Mostriamo quindi la classifica a schermo:

```c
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
```

Il calcolo dei distacchi è banale: dopo l'ordinamento il primo pilota è in pole position, per cui basta sottrarre il suo tempo a quello di ciascuno degli altri. Notiamo come i distacchi non vengano salvati in un vettore apposito, dato che ci servono soltanto per la scrittura su file.

```c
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
```

Il `main` sarà quindi il seguente; il numero di piloti è scelto dall'utente mediante la funzione `leggi_intero` vista nell'Esercitazione 1.

```c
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
```

Il codice completo è disponibile nel file `esercitazione_6.c`.
