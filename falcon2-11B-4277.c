//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

void shuffle(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int arr1[MAX_SIZE], arr2[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        arr1[i] = rand() % 10;
        arr2[i] = rand() % 10;
    }

    shuffle(arr1, MAX_SIZE);
    shuffle(arr2, MAX_SIZE);

    printf("Original Arrays: \n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\n");

    printf("Shuffled Arrays: \n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\n");

    int matches = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (arr1[i] == arr2[i]) {
            matches++;
        }
    }

    printf("Matches: %d\n", matches);

    return 0;
}