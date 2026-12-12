#include <stdio.h>

/**
 * @brief Salva su file i dati anagrafici di una persona.
 *
 * Usiamo const perché le stringhe devono essere intese in sola lettura e non modificabili.
 *
 * @param nome Nome della persona.
 * @param cognome Cognome della persona.
 * @param eta Età della persona, in anni.
 * @param nomeFile Percorso del file da creare (se esiste, viene sovrascritto).
 */
void salva_dati_su_file(const char* nome, const char* cognome, int eta, const char* nomeFile) {
    // 1. Dichiarazione del puntatore a file
    FILE* filePuntatore;

    // 2. Creazione del file in modalità di scrittura
    filePuntatore = fopen(nomeFile, "w");

    // 3. Controllo dell'apertura
    // Se fopen non riesce ad aprire il file restituisce NULL.
    // Controllo fondamentale per evitare bug.
    if (filePuntatore == NULL) {
        printf("Errore critico durante l'apertura del file!\n");
    } else {
        // 4. Scrittura formattata su file mediante fprintf.
        fprintf(filePuntatore, "Nome:\t\t%s\n", nome);
        fprintf(filePuntatore, "Cognome:\t%s\n", cognome);
        fprintf(filePuntatore, "Eta':\t\t%d\n", eta);
        // 5. Chiusura del file
        fclose(filePuntatore);
    }
}

/**
 * @brief Punto di ingresso del programma: acquisisce i dati dall'utente e li salva su file.
 * @return 0 in caso di terminazione corretta, 1 in caso di input non valido.
 */
int main() {
    char nome[50];
    char cognome[50];
    int eta;

    printf("Inserisci il tuo nome: ");
    if (scanf("%49s", nome) != 1) {
        printf("Errore: nome non valido.\n");
        return 1;
    }

    printf("Inserisci il tuo cognome: ");
    if (scanf("%49s", cognome) != 1) {
        printf("Errore: cognome non valido.\n");
        return 1;
    }

    printf("Inserisci la tua eta': ");
    if (scanf("%d", &eta) != 1) {
        printf("Errore: eta' non valida.\n");
        return 1;
    }

    salva_dati_su_file(nome, cognome, eta, "dati_utente.txt");

    return 0;
}
