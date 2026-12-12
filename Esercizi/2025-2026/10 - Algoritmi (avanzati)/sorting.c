#include "sorting.h"

void selection_sort(int* vettore, int size) {
    for (int i = 0; i < size; i++) {
        int k = i;
        for (int j = i + 1; j < size; j++) {
            if (vettore[j] < vettore[k]) {
                k = j;
            }
        }
        int tmp = vettore[k];
        vettore[k] = vettore[i];
        vettore[i] = tmp;
    }
}

void bubble_sort(int* vettore, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = (size - 1); j > i; j--) {
            if (vettore[j] < vettore[j-1]) {
                int tmp = vettore[j];
                vettore[j] = vettore[j-1];
                vettore[j-1] = tmp;
            }
        }
    }
}

void insertion_sort(int* vettore, int size) {
    for (int i = 1; i < size; i++) {
        int j = i - 1;
        int tmp = vettore[i];
        while (j >= 0 && vettore[j] > tmp) {
            vettore[j+1] = vettore[j];
            j--;
        }
        vettore[j+1] = tmp;
    }
}
