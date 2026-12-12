### Traccia
Un sensore installato in un supermercato rileva le temperature a intervalli regolari di $15$ minuti. Tuttavia, dopo $N$ misurazioni, un operatore si accorge della presenza di valori *fuori scala*, che evidenziano che il sensore è difettoso. Si crei un programma che calcoli la media dei valori *in scala*, calcolando inoltre la percentuale di incidenza dei valori fuori scala rispetto al computo totale.
#### Esercizio 1 – Diagramma di flusso
Definire, mediante Flowgorithm, un opportuno diagramma di flusso che simuli la lettura di $N$ misurazioni. Si implementi inoltre una funzione di *anomaly detection* che notifichi a schermo l'utente in caso di lettura presumibilmente errata.
#### Esercizio 2 – Programmazione
Si implementi l'intero flusso di lavoro precedentemente illustrato, salvando in un file `sensore.txt` le informazioni riguardanti la media dei valori in scala e quelle relative alla percentuale di incidenza dei valori fuori scala, usando la seguente formattazione:

**REPORT TEMPERATURE  
Temperatura media: 19 C  
Percentuale letture errate: 24%**

N.B. Dato che le misure saranno generate casualmente, è *necessario generalizzare in maniera opportuna*.
### Soluzione
Questa traccia presenta qualche complessità in più delle precedenti, ma soltanto dal punto di vista *interpretativo*. Infatti, la traccia non ci dice quali sono i valori da considerare *fuori scala*, ma parla soltanto di un generico *supermercato*. Tuttavia, possiamo assumere che in un supermercato i dipendenti ed i clienti non debbano stare né troppo freddi, né troppo caldi, per cui possiamo *supporre* che la temperatura debba essere compresa tra 15 e 25 gradi centigradi. Ovviamente, questa è una scelta del programmatore!

Una volta compreso questo dettaglio, il resto della traccia è banale. Dovremo infatti:
1. Generare in maniera casuale $N$ temperature, ad esempio comprese tra $0$ e $40$ gradi.
2. Verificare quali sono al di fuori del range, e non considerarle nella media.
3. Contare quali sono al di fuori del range e calcolare l'incidenza totale.

Occhio ad un caso limite: se *tutte* le letture sono fuori scala, la media non è definita, e dovremo evitare di dividere per zero.
#### Esercizio 1
Una possibile logica per il diagramma di flusso è la seguente.
##### Funzione principale
- Dichiara un intero $N$ (numero letture).
- Dichiara un vettore `Temperature[N]`.
- Chiama la funzione `caricaTemperature(Temperature, N)`.
- Chiama la funzione `rilevaAnomalie(Temperature, N)`.
- Chiama la funzione `calcolaMedia(Temperature, N)`.
- Chiama la funzione `calcolaPercentualeErrori(Temperature, N)`.
#### Esercizio 2
In questo caso, è richiesto il porting in C del diagramma fatto in Flowgorithm, oltre al salvataggio delle statistiche su un file di testo. Partiamo dalle costanti che descrivono il problema:

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LETTURE 1000      // Numero massimo di letture gestibili
#define TEMP_MIN_SCALA 15     // Temperatura minima considerata in scala (C)
#define TEMP_MAX_SCALA 25     // Temperatura massima considerata in scala (C)
#define TEMP_MIN_GENERATA 0   // Temperatura minima generata dal sensore simulato (C)
#define TEMP_MAX_GENERATA 40  // Temperatura massima generata dal sensore simulato (C)
```

La verifica "la temperatura è in scala?" serve in più punti del programma: conviene quindi isolarla in una funzione, così da poter cambiare l'intervallo in un unico punto.

```c
/**
 * @brief Verifica se una temperatura è in scala.
 *
 * Si assume che, in un supermercato, una temperatura plausibile sia
 * compresa tra TEMP_MIN_SCALA e TEMP_MAX_SCALA: si tratta di una scelta progettuale.
 *
 * @param temperatura Temperatura da verificare, in gradi centigradi.
 * @return true se la temperatura è in scala, false altrimenti.
 */
bool in_scala(int temperatura) {
    return temperatura >= TEMP_MIN_SCALA && temperatura <= TEMP_MAX_SCALA;
}
```

Separiamo quindi la simulazione delle letture dalla funzione di *anomaly detection*: ogni funzione deve occuparsi di un solo compito.

```c
/**
 * @brief Simula N letture del sensore, generando temperature casuali.
 * @param temperature Vettore in cui salvare le letture, in gradi centigradi.
 * @param n Numero di letture.
 */
void carica_temperature(int temperature[], int n) {
    for (int i = 0; i < n; i++) {
        temperature[i] = TEMP_MIN_GENERATA + rand() % (TEMP_MAX_GENERATA - TEMP_MIN_GENERATA + 1);
    }
}
```

```c
/**
 * @brief Anomaly detection: mostra a schermo ogni lettura, segnalando quelle fuori scala.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture.
 */
void rileva_anomalie(const int temperature[], int n) {
    for (int i = 0; i < n; i++) {
        if (in_scala(temperature[i])) {
            printf("Lettura %d: %d C - OK\n", i + 1, temperature[i]);
        } else {
            printf("Lettura %d: %d C - ATTENZIONE: anomalia rilevata!\n", i + 1, temperature[i]);
        }
    }
}
```

Procediamo adesso a definire le funzioni di calcolo. Notiamo come `calcola_media` gestisca il caso in cui non vi sia alcuna lettura in scala.

```c
/**
 * @brief Conta le letture in scala.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture.
 * @return Il numero di letture in scala.
 */
int conta_in_scala(const int temperature[], int n) {
    int conteggio = 0;
    for (int i = 0; i < n; i++) {
        if (in_scala(temperature[i])) {
            conteggio++;
        }
    }
    return conteggio;
}
```

```c
/**
 * @brief Calcola la media delle sole letture in scala.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture.
 * @return La media delle letture in scala, oppure 0 se non ce n'è nessuna
 *         (così da evitare la divisione per zero).
 */
double calcola_media(const int temperature[], int n) {
    int somma = 0;
    int numValide = 0;
    for (int i = 0; i < n; i++) {
        if (in_scala(temperature[i])) {
            somma += temperature[i];
            numValide++;
        }
    }
    if (numValide == 0) {
        return 0;
    }
    return (double) somma / numValide;
}
```

```c
/**
 * @brief Calcola la percentuale di letture fuori scala sul totale.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture (maggiore di zero).
 * @return La percentuale di letture fuori scala, tra 0 e 100.
 */
double calcola_percentuale_errori(const int temperature[], int n) {
    int numErrate = n - conta_in_scala(temperature, n);
    return (double) numErrate / n * 100.0;
}
```

Infine, salviamo il report su file. Per stampare il simbolo di percentuale con `fprintf` dovremo scrivere `%%`, dato che `%` introduce uno specificatore di formato.

```c
/**
 * @brief Salva su file il report delle temperature.
 * @param nomeFile Percorso del file da creare.
 * @param temperature Letture del sensore, in gradi centigradi.
 * @param n Numero di letture.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool salva_report(const char* nomeFile, const int temperature[], int n) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "REPORT TEMPERATURE\n");
    if (conta_in_scala(temperature, n) > 0) {
        fprintf(fp, "Temperatura media: %.0f C\n", calcola_media(temperature, n));
    } else {
        fprintf(fp, "Temperatura media: non disponibile (nessuna lettura in scala)\n");
    }
    fprintf(fp, "Percentuale letture errate: %.0f%%\n", calcola_percentuale_errori(temperature, n));
    fclose(fp);
    return true;
}
```

Possiamo quindi implementare il nostro `main` come segue. La funzione `srand` va chiamata una sola volta, all'avvio del programma: chiamarla più volte a breve distanza (ad esempio, dentro una funzione richiamata più volte) produrrebbe sempre la stessa sequenza di numeri.

```c
/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    // srand va chiamata una sola volta, all'avvio del programma
    srand(time(NULL));

    int n = leggi_intero("Numero di misurazioni effettuate: ", 1, MAX_LETTURE);
    int temperature[n];

    carica_temperature(temperature, n);
    rileva_anomalie(temperature, n);

    if (!salva_report("sensore.txt", temperature, n)) {
        printf("Errore nell'apertura del file!\n");
        return 1;
    }
    printf("Report salvato su sensore.txt\n");
    return 0;
}
```

Il codice completo, comprensivo della funzione `leggi_intero` vista nell'Esercitazione 1, è disponibile nel file `esercitazione_4.c`.
