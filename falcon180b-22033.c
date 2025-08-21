//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_DESTINATIONS 10

typedef struct {
    int id;
    int destination;
} Bag;

void sortBags(Bag bags[], int size);

int main() {
    srand(time(NULL));

    Bag bags[MAX_BAGS];
    int numBags, numDestinations;

    printf("Enter the number of bags: ");
    scanf("%d", &numBags);

    for (int i = 0; i < numBags; i++) {
        printf("Enter the ID of bag %d: ", i + 1);
        scanf("%d", &bags[i].id);

        printf("Enter the destination of bag %d: ", i + 1);
        scanf("%d", &bags[i].destination);
    }

    printf("Enter the number of destinations: ");
    scanf("%d", &numDestinations);

    for (int i = 0; i < numDestinations; i++) {
        printf("Enter the ID of destination %d: ", i + 1);
        scanf("%d", &bags[i].destination);
    }

    sortBags(bags, numBags);

    printf("Sorted bags:\n");
    for (int i = 0; i < numBags; i++) {
        printf("ID: %d, Destination: %d\n", bags[i].id, bags[i].destination);
    }

    return 0;
}

void sortBags(Bag bags[], int size) {
    if (size <= 1)
        return;

    int mid = size / 2;

    sortBags(bags, mid);
    sortBags(bags + mid, size - mid);

    merge(bags, mid);
}

void merge(Bag bags[], int mid) {
    Bag temp[MAX_BAGS];
    int i, j, k;

    i = 0;
    j = mid;
    k = 0;

    while (i < mid && j < MAX_BAGS) {
        if (bags[i].destination <= bags[j].destination) {
            temp[k++] = bags[i++];
        } else {
            temp[k++] = bags[j++];
        }
    }

    while (i < mid) {
        temp[k++] = bags[i++];
    }

    while (j < MAX_BAGS) {
        temp[k++] = bags[j++];
    }

    for (int l = 0; l < MAX_BAGS; l++) {
        bags[l] = temp[l];
    }
}