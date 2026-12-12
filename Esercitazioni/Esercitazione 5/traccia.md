### Traccia
Un'azienda agricola gestisce un certo numero di silos di grano, ognuno dei quali ha una certa capacità massima, assieme ad un livello di riempimento attuale. Creare un programma che identifichi quali silos necessitano di rifornimento urgente, implementando una logica di *allerta* per i silos che scendono al di sotto di una certa soglia critica.
#### Esercizio 1 – Diagramma di flusso
Definire un diagramma di flusso che permetta di implementare detta logica di allerta.
#### Esercizio 2 – Programmazione
Si implementi, mediante linguaggio C, una soluzione opportuna, salvando sul file `silos.txt` l'elenco dei silos critici, assieme alla quantità di grano da ordinare.
### Soluzione
I punti da considerare per la risoluzione di questa traccia sono i seguenti.
1. Ogni silos è descritto da *due* valori: la capacità massima ed il livello di riempimento attuale. Generiamoli in maniera casuale, assicurandoci che il livello non superi la capacità.
2. Dato che i silos hanno capacità diverse, la soglia critica va espressa in *percentuale* di riempimento: 100 tonnellate di grano sono poche per un silos da 1000, ma tante per uno da 120.
3. Iterare sui silos alla ricerca di tutti quelli al di sotto della soglia $t$ (ad esempio, $25\%$), calcolando per ciascuno la quantità di grano necessaria a riempirlo.
#### Esercizio 1
Una possibile logica per il diagramma di flusso è la seguente.
##### Funzione principale
- Dichiara un numero $N$ (numero silos).
- Dichiara due vettori `Capacita[N]` e `Riempimento[N]`.
- Chiama la funzione `caricaSilos(Capacita, Riempimento, N)`.
- Chiama la funzione `lanciaAlert(Capacita, Riempimento, N)`.

In particolare, la funzione `lanciaAlert` mostrerà a schermo un messaggio per ogni silos con riempimento sotto soglia.
#### Esercizio 2
In C possiamo raggruppare i due valori che descrivono un silos in un'apposita `struct`, invece di gestire due vettori paralleli:

```c
/**
 * @brief Silos di grano: capacità massima e livello di riempimento attuale.
 */
typedef struct {
    int capacita;   // Capacità massima, in tonnellate
    int livello;    // Grano attualmente presente, in tonnellate
} Silos;
```

Procediamo quindi a definire la funzione di caricamento. Capacità e livello sono espressi in tonnellate, e la capacità è compresa tra `CAPACITA_MIN` e `CAPACITA_MAX`:

```c
/**
 * @brief Genera in modo casuale capacità e livello di riempimento di ciascun silos.
 * @param silos Vettore di silos da caricare.
 * @param n Numero di silos.
 */
void carica_silos(Silos silos[], int n) {
    for (int i = 0; i < n; i++) {
        silos[i].capacita = CAPACITA_MIN + rand() % (CAPACITA_MAX - CAPACITA_MIN + 1);
        silos[i].livello = rand() % (silos[i].capacita + 1);
    }
}
```

Definiamo poi due piccole funzioni di supporto, che calcolano la percentuale di riempimento e la quantità di grano da ordinare:

```c
/**
 * @brief Calcola la percentuale di riempimento di un silos.
 * @param s Silos da analizzare.
 * @return La percentuale di riempimento, tra 0 e 100.
 */
double percentuale_riempimento(Silos s) {
    return (double) s.livello / s.capacita * 100.0;
}
```

```c
/**
 * @brief Calcola la quantità di grano da ordinare per riempire completamente un silos.
 * @param s Silos da analizzare.
 * @return La quantità da ordinare, in tonnellate.
 */
int quantita_da_ordinare(Silos s) {
    return s.capacita - s.livello;
}
```

A questo punto possiamo implementare la funzione `lancia_alert`, che dovrà scrivere su file. Se nessun silos è sotto soglia, lo indichiamo esplicitamente, così che il file non resti vuoto.

```c
/**
 * @brief Lancia un'allerta per ogni silos sotto la soglia critica e salva su file
 * l'elenco dei silos critici, con la quantità di grano da ordinare.
 * @param nomeFile Percorso del file da creare.
 * @param silos Vettore di silos.
 * @param n Numero di silos.
 * @param soglia Soglia critica, in percentuale di riempimento.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool lancia_alert(const char* nomeFile, const Silos silos[], int n, int soglia) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "SILOS SOTTO LA SOGLIA CRITICA DEL %d%%\n", soglia);
    int numCritici = 0;
    for (int i = 0; i < n; i++) {
        double percentuale = percentuale_riempimento(silos[i]);
        if (percentuale < soglia) {
            int daOrdinare = quantita_da_ordinare(silos[i]);
            fprintf(fp, "Silos %d: riempimento al %.1f%% (%d t su %d t). Ordinare %d t di grano.\n",
                    i + 1, percentuale, silos[i].livello, silos[i].capacita, daOrdinare);
            printf("Allerta: silos %d sotto la soglia critica (%.1f%%)\n", i + 1, percentuale);
            numCritici++;
        }
    }
    if (numCritici == 0) {
        fprintf(fp, "Nessun silos critico.\n");
        printf("Nessun silos sotto la soglia critica.\n");
    }
    fclose(fp);
    return true;
}
```

Il `main` sarà quindi il seguente. Sia il numero di silos sia la soglia critica sono scelti dall'utente mediante la funzione `leggi_intero` vista nell'Esercitazione 1.

```c
/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    srand(time(NULL));

    int n = leggi_intero("Numero di silos: ", 1, MAX_SILOS);
    int soglia = leggi_intero("Soglia critica di riempimento (%): ", 1, 99);
    Silos silos[n];

    carica_silos(silos, n);
    if (!lancia_alert("silos.txt", silos, n, soglia)) {
        printf("Errore nell'apertura del file!\n");
        return 1;
    }
    printf("Elenco dei silos critici salvato su silos.txt\n");
    return 0;
}
```

Il codice completo è disponibile nel file `esercitazione_5.c`.
