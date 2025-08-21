//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: Romeo and Juliet
// A tale of two lovers, torn apart by a feud
// Algorithm: Romeo and Juliet Search

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The Montagues and Capulets
int Montagues[] = {16, 25, 42, 57, 63, 78, 94};
int Capulets[] = {9, 13, 21, 34, 55, 72, 89};
int nMontagues = sizeof(Montagues) / sizeof(Montagues[0]);
int nCapulets = sizeof(Capulets) / sizeof(Capulets[0]);

// The star-crossed lovers
int Romeo = 25;
int Juliet = 55;

// Their meeting place
int rendezvous = -1;

// Prologue
int main() {

    // The fateful encounter
    printf("Romeo: ");
    rendezvous = search(Montagues, nMontagues, Romeo);
    if (rendezvous != -1) printf("Romeo found at %d\n", rendezvous);

    printf("Juliet: ");
    rendezvous = search(Capulets, nCapulets, Juliet);
    if (rendezvous != -1) printf("Juliet found at %d\n", rendezvous);

    // A tragic end
    if (rendezvous == -1) {
        printf("Alas, their love was forbidden.\n");
        return 1;
    }

    printf("Their meeting arranged at %d\n", rendezvous);
    return 0;
}

// A search function that can find love in all the wrong places
int search(int *array, int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (array[mid] == target) {
            return mid;
        } else if (array[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}