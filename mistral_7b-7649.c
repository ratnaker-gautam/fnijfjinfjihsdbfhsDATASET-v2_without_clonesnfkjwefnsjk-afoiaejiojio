//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 50

int main() {
    int arr[MAX], i, j, temp, rand_index1, rand_index2;

    srand(time(NULL));

    printf("Randomly generated array:\n");
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
        printf("%d ", arr[i]);
    }

    printf("\n\nBegin the sorting ritual...\n");

    for (i = 0; i < MAX - 1; i++) {
        for (j = 0; j < MAX - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                rand_index1 = j;
                rand_index2 = j + 1;

                // Unleash the randomness!
                if ((rand() % 10) < 5) {
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                } else {
                    // Selection sort-like swap if the random number is not less than 5
                    if ((rand() % 10) > 5) {
                        if (arr[rand_index1] > arr[rand_index2]) {
                            arr[rand_index1] ^= arr[rand_index2];
                            arr[rand_index2] ^= arr[rand_index1];
                            arr[rand_index1] ^= arr[rand_index2];
                        }
                    }
                }
            }
        }

        // Bubble sort-like last iteration check
        if (i == MAX - 2) {
            for (j = 0; j < MAX - i - 1; j++) {
                if (arr[j] > arr[j + 1]) {
                    temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }

    printf("\nSorted array after the ritual:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}