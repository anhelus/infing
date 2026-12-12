#include <stdio.h>

// Usiamo una variabile globale, quindi visibile ovunque nel programma
int lato = 5;

/**
 * @brief Calcola l'area del quadrato a partire dalla variabile globale lato.
 *
 * Il parametro è stato rimosso: se ne dichiarassimo uno (o una variabile locale)
 * con lo stesso nome, questo avrebbe precedenza sulla variabile globale!
 *
 * @return L'area del quadrato.
 */
int calcola_area_quadrato() {
    int area = lato * lato;
    return area;
}

/**
 * @brief Calcola il perimetro del quadrato a partire dalla variabile globale lato.
 * @return Il perimetro del quadrato.
 */
int calcola_perimetro_quadrato() {
    int perimetro = lato * 4;
    return perimetro;
}

/**
 * @brief Punto di ingresso del programma.
 * @return 0 in caso di terminazione corretta.
 */
int main() {
    // int lato = 5;
    int area = calcola_area_quadrato();
    int perimetro = calcola_perimetro_quadrato();
    printf("Il valore dell'area è: %d \n", area);
    printf("Il valore del perimetro è: %d \n", perimetro);
    return 0;
}
