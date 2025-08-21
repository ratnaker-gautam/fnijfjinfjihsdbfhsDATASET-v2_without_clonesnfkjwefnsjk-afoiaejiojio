//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int key;
    int size;
    char data[MAX_SIZE];
} Item;

void swap(Item *a, Item *b) {
    Item temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void greedy_sort(Item arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].size > arr[j + 1].size) {
                swap(&arr[j], &arr[j + 1]);
            }
            else if (arr[j].size == arr[j + 1].size && arr[j].key > arr[j + 1].key) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main() {
    int n, i;
    printf("Enter the number of items: ");
    scanf("%d", &n);

    Item items[n];

    printf("\nEnter the data and key for each item:\n");
    for (i = 0; i < n; i++) {
        printf("Item %d: ", i + 1);
        scanf("%s%d", items[i].data, &items[i].key);
        items[i].size = strlen(items[i].data) + 1;
    }

    printf("\nBefore sorting:\n");
    for (i = 0; i < n; i++) {
        printf("Item %d: Key = %d, Size = %d, Data = %s\n", i + 1, items[i].key, items[i].size, items[i].data);
    }

    greedy_sort(items, n);

    printf("\nAfter sorting:\n");
    for (i = 0; i < n; i++) {
        printf("Item %d: Key = %d, Size = %d, Data = %s\n", i + 1, items[i].key, items[i].size, items[i].data);
    }

    return 0;
}