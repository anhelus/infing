#include <stdio.h>
#include <stdbool.h>

#define NUM_VETTURE 3
#define QUALIFICATI 1

struct Vettura {
    int numero_gara;
    double tempo;
} typedef Vettura;

bool controlla_numero_gara(Vettura vetture[], int n, int numero_gara);
void acquisisci_tempi(Vettura vetture[], int n);
void ordina_per_tempo(Vettura vetture[], int n);
void stampa_classifica(Vettura vetture[], int n, int n_qualificati);
void stampa_classifica_su_file(Vettura vetture[], int n, int n_qualificati, const char* filename);

int main() {

    Vettura vetture[NUM_VETTURE];

    acquisisci_tempi(vetture, NUM_VETTURE);

    ordina_per_tempo(vetture, NUM_VETTURE);

    stampa_classifica(vetture, NUM_VETTURE, QUALIFICATI);

    stampa_classifica_su_file(vetture, NUM_VETTURE, QUALIFICATI, "classifica.txt");

    return 0;
}

bool controlla_numero_gara(Vettura vetture[], int n, int numero_gara) {
    for (int i = 0; i < n; i++) {
        if (vetture[i].numero_gara == numero_gara) {
            return true; // Numero di gara già presente
        }
    }
    return false; // Numero di gara non presente
}

/*
 * TODO Utilizzare un vettore di struct per memorizzare i dati sulle vetture
 */
void acquisisci_tempi(Vettura vetture[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Inserisci numero di gara e tempo della vettura %d: ", i + 1);
        scanf("%d %lf", &vetture[i].numero_gara, &vetture[i].tempo);
        if (vetture[i].tempo < 0 || vetture[i].numero_gara < 0 || controlla_numero_gara(vetture, i, vetture[i].numero_gara)) {
            printf("Dati non validi. Riprova.\n");
            i--;
        }
    }
}

void ordina_per_tempo(Vettura vetture[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (vetture[j].tempo < vetture[min_idx].tempo)
                min_idx = j;
        }
        // Scambio dei tempi
        double tmp_time = vetture[min_idx].tempo;
        vetture[min_idx].tempo = vetture[i].tempo;
        vetture[i].tempo = tmp_time;
        // Scambio dei numeri di gara corrispondenti
        int tmp_num = vetture[min_idx].numero_gara;
        vetture[min_idx].numero_gara = vetture[i].numero_gara;
        vetture[i].numero_gara = tmp_num;
    }   
}

void stampa_classifica(Vettura vetture[], int n, int n_qualificati) {
    for (int i = 0; i < n; i++) {
        printf("Posizione %d: Vettura %d - Tempo: %.2f secondi", i + 1, vetture[i].numero_gara, vetture[i].tempo);
        if (i < n_qualificati) {
            printf(" (Qualificata)");
        }
        printf("\n");
    }
}

void stampa_classifica_su_file(Vettura vetture[], int n, int n_qualificati, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Errore nell'apertura del file.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(file, "Posizione %d: Vettura %d - Tempo: %.2f secondi", i + 1, vetture[i].numero_gara, vetture[i].tempo);
        if (i < n_qualificati) {
            fprintf(file, " (Qualificata)");
        }
        fprintf(file, "\n");
    }

    fclose(file);
}