//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int arr[SIZE], min, i;
    char *messages[] = {
        "Wow, I can't believe it! The smallest number is...",
        "Can you guess what the smallest number is? It's...",
        "Hold on a minute! The smallest number is actually...",
        "You're not going to believe this! The smallest number is..."
    };

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100 + 1;
    }

    min = arr[0];
    for (i = 0; i < SIZE; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    printf("%s %d!\n", messages[rand() % 4], min);

    bubbleSort(arr, SIZE);

    printf("\n%s\n", messages[rand() % 4]);
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}