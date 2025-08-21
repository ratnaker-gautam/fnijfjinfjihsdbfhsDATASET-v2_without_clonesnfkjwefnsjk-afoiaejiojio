//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 1000

typedef struct {
    int key;
    char name[50];
} Element;

void swap(Element* a, Element* b) {
    Element temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void print_arr(Element arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("(%d, %s) ", arr[i].key, arr[i].name);
    }
    printf("\n");
}

void happy_birthday(Element arr[], int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j].key > arr[j + 1].key) {
                swap(&arr[j], &arr[j + 1]);
            }
            if ((j + 1) % 10 == 0) {
                printf("Happy Birthday! ");
                for (int k = 0; k <= i; k++) {
                    printf("%s ", arr[k].name);
                }
                printf("\n");
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Element arr[MAX];
    int i, j, k;
    for (i = 0; i < MAX; i++) {
        arr[i].key = rand() % 100;
        arr[i].name[0] = 'A' + rand() % 26;
        arr[i].name[1] = 'A' + rand() % 26;
        arr[i].name[2] = 'A' + rand() % 26;
        arr[i].name[3] = '\0';
    }

    clock_t start = clock();
    happy_birthday(arr, MAX);
    clock_t end = clock();

    printf("Sorted array in %f seconds:\n", (float)(end - start) / CLOCKS_PER_SEC);
    print_arr(arr, MAX);

    return 0;
}