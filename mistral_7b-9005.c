//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_N 1000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int length;
} Word;

void swap(Word *a, Word *b) {
    Word temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Word arr[], int low, int high) {
    char pivot = arr[high].word[0];
    int i = (low - 1);

    for (int j = low; j < high; j++) {
        if (arr[j].length > 0 && arr[j].word[0] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(Word arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    Word array[MAX_N];
    int n, i;

    printf("Enter the number of words: ");
    scanf("%d", &n);

    printf("Enter %d words:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%s", array[i].word);
        array[i].length = strlen(array[i].word);
    }

    quickSort(array, 0, n - 1);

    printf("\nSorted words:\n");
    for (i = 0; i < n; i++) {
        printf("%s\n", array[i].word);
    }

    return 0;
}