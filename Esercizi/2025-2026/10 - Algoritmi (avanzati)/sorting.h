#ifndef SORTING_H
#define SORTING_H

/**
 * @brief Ordina un vettore in modo crescente mediante selection sort.
 * @param vettore Vettore da ordinare (modificato sul posto).
 * @param size Numero di elementi del vettore.
 */
void selection_sort(int* vettore, int size);

/**
 * @brief Ordina un vettore in modo crescente mediante bubble sort.
 * @param vettore Vettore da ordinare (modificato sul posto).
 * @param size Numero di elementi del vettore.
 */
void bubble_sort(int* vettore, int size);

/**
 * @brief Ordina un vettore in modo crescente mediante insertion sort.
 * @param vettore Vettore da ordinare (modificato sul posto).
 * @param size Numero di elementi del vettore.
 */
void insertion_sort(int* vettore, int size);

#endif
