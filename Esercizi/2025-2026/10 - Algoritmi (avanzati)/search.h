#ifndef SEARCH_H
#define SEARCH_H

#include <stdbool.h>

/**
 * @brief Ricerca lineare di un valore in un vettore.
 * @param vettore Vettore in cui cercare.
 * @param size Numero di elementi del vettore.
 * @param k Valore da cercare.
 * @return true se k è presente nel vettore, false altrimenti.
 */
bool linear_search(int* vettore, int size, int k);

/**
 * @brief Ricerca binaria di un valore in un vettore ordinato in modo crescente.
 * @param vettore Vettore ordinato in cui cercare.
 * @param size Numero di elementi del vettore.
 * @param k Valore da cercare.
 * @return true se k è presente nel vettore, false altrimenti.
 */
bool binary_search(int* vettore, int size, int k);

#endif
