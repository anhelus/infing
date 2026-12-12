### Traccia
Un ponte autostradale è dotato di $N$ sensori di carico che registrano il peso dei mezzi in transito (in tonnellate). Si progetti un opportuno sistema di reportistica.
#### Esercizio 1 – Diagramma di flusso
Definire un apposito diagramma di flusso per mostrare a schermo i carichi passati sugli $N$ sensori.
#### Esercizio 2 – Programmazione
Si definisca un programma in grado di ordinare i carichi dal più pesante al più leggero, generando contestualmente un report che restituisca un messaggio di allerta per ogni carico superiore ad un certo limite consentito.
### Soluzione
I punti da considerare per la risoluzione di questa traccia sono i seguenti.
1. Simulare le rilevazioni degli $N$ sensori, generando in maniera casuale dei carichi (ad esempio, tra 1 e 60 tonnellate).
2. Mostrare a schermo i carichi rilevati da ciascun sensore.
3. Acquisire dall'utente il limite di sicurezza, verificando che sia un valore positivo.
4. Ordinare i carichi in modo decrescente e scrivere il report, segnalando ogni carico oltre il limite.
#### Esercizio 2
Come nell'Esercitazione 6, ordinare un semplice vettore di carichi ci farebbe perdere l'informazione su quale sensore ha registrato ciascun valore. Usiamo quindi un'apposita `struct`:

```c
/**
 * @brief Mezzo in transito: sensore che lo ha rilevato e carico misurato.
 *
 * Teniamo insieme sensore e carico così che, dopo l'ordinamento,
 * ogni carico resti associato al sensore che lo ha registrato.
 */
typedef struct {
    int sensore;
    double carico;   // Peso del mezzo, in tonnellate
} Mezzo;
```

Il limite di sicurezza è un valore decimale, per cui affianchiamo alla funzione `leggi_intero` vista nell'Esercitazione 1 un'analoga funzione per i numeri reali. Notiamo come, per leggere un `double` con `scanf`, si debba usare lo specificatore `%lf`.

```c
/**
 * @brief Legge da tastiera un numero reale compreso in (min, max].
 *
 * La richiesta viene ripetuta finché l'utente non inserisce un valore valido.
 *
 * @param messaggio Messaggio da mostrare all'utente.
 * @param min Estremo inferiore (escluso).
 * @param max Estremo superiore (incluso).
 * @return Il valore inserito dall'utente.
 */
double leggi_reale(const char* messaggio, double min, double max) {
    double valore;
    bool valido;
    do {
        printf("%s", messaggio);
        int letti = scanf("%lf", &valore);
        if (letti == EOF) {
            printf("\nInput terminato inaspettatamente.\n");
            exit(1);
        }
        svuota_buffer();
        valido = (letti == 1 && valore > min && valore <= max);
        if (!valido) {
            printf("Valore non valido! Inserire un numero maggiore di %.2f e non superiore a %.2f.\n", min, max);
        }
    } while (!valido);
    return valore;
}
```

Simuliamo quindi le rilevazioni e mostriamole a schermo. Per ottenere carichi con una cifra decimale, generiamo un intero in decimi di tonnellata e lo dividiamo per 10.

```c
/**
 * @brief Simula le rilevazioni degli N sensori, generando carichi casuali.
 *
 * I carichi hanno una cifra decimale e sono compresi tra CARICO_MIN e CARICO_MAX tonnellate.
 *
 * @param mezzi Vettore in cui salvare le rilevazioni.
 * @param n Numero di sensori.
 */
void carica_mezzi(Mezzo mezzi[], int n) {
    for (int i = 0; i < n; i++) {
        mezzi[i].sensore = i + 1;
        mezzi[i].carico = CARICO_MIN + (rand() % ((CARICO_MAX - CARICO_MIN) * 10 + 1)) / 10.0;
    }
}
```

```c
/**
 * @brief Mostra a schermo i carichi rilevati da ciascun sensore.
 * @param mezzi Rilevazioni dei sensori.
 * @param n Numero di sensori.
 */
void mostra_carichi(const Mezzo mezzi[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Sensore %d: %.1f t\n", mezzi[i].sensore, mezzi[i].carico);
    }
}
```

L'ordinamento è un selection sort con il criterio invertito:

```c
/**
 * @brief Ordina i mezzi dal più pesante al più leggero.
 *
 * È un selection sort, ma con l'ordinamento invertito: a ogni passo
 * si cerca il massimo anziché il minimo.
 *
 * @param mezzi Vettore di mezzi da ordinare (modificato sul posto).
 * @param n Numero di mezzi.
 */
void ordina_decrescente(Mezzo mezzi[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (mezzi[j].carico > mezzi[maxIdx].carico) {
                maxIdx = j;
            }
        }
        Mezzo tmp = mezzi[maxIdx];
        mezzi[maxIdx] = mezzi[i];
        mezzi[i] = tmp;
    }
}
```

Infine, generiamo il report, mostrando le allerte anche a schermo:

```c
/**
 * @brief Genera il report dei carichi su file, con un'allerta per ogni carico oltre il limite.
 *
 * Le allerte vengono mostrate anche a schermo.
 *
 * @param nomeFile Percorso del file da creare.
 * @param mezzi Mezzi ordinati per carico decrescente.
 * @param n Numero di mezzi.
 * @param limite Limite di sicurezza, in tonnellate.
 * @return true se il file è stato scritto correttamente, false altrimenti.
 */
bool genera_report(const char* nomeFile, const Mezzo mezzi[], int n, double limite) {
    FILE* fp = fopen(nomeFile, "w");
    if (fp == NULL) {
        return false;
    }
    fprintf(fp, "REPORT STRESS STRUTTURALE PONTE\n");
    fprintf(fp, "Limite di sicurezza impostato: %.2f t\n", limite);

    int numCritici = 0;
    for (int i = 0; i < n; i++) {
        fprintf(fp, "Sensore %d: %.1f t", mezzi[i].sensore, mezzi[i].carico);
        if (mezzi[i].carico > limite) {
            fprintf(fp, " [ATTENZIONE: OLTRE LIMITE]");
            printf("ATTENZIONE: il sensore %d ha rilevato %.1f t, oltre il limite!\n",
                   mezzi[i].sensore, mezzi[i].carico);
            numCritici++;
        }
        fprintf(fp, "\n");
    }
    fprintf(fp, "Totale mezzi transitati: %d\n", n);
    fprintf(fp, "Totale mezzi oltre il limite: %d\n", numCritici);
    fclose(fp);
    return true;
}
```

Il `main` sarà quindi il seguente.

```c
/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta, 1 in caso di errore sul file.
 */
int main() {
    srand(time(NULL));

    int n = leggi_intero("Numero di sensori di carico: ", 1, MAX_SENSORI);
    Mezzo mezzi[n];

    carica_mezzi(mezzi, n);
    mostra_carichi(mezzi, n);

    double limite = leggi_reale("Inserire il carico limite di sicurezza (t): ", 0, LIMITE_MAX);

    ordina_decrescente(mezzi, n);
    if (!genera_report("ponte.txt", mezzi, n, limite)) {
        printf("Errore: impossibile creare il file di report.\n");
        return 1;
    }
    printf("Report salvato su ponte.txt\n");
    return 0;
}
```

Il codice completo è disponibile nel file `esercitazione_7.c`.
