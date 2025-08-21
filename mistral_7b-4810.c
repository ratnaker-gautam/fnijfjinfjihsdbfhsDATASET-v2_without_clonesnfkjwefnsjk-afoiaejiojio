//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

typedef struct {
    char key[20];
    int value;
} Element;

void swap(Element *a, Element *b) {
    Element temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

int binary_search(Element arr[], int l, int r, const char *x) {
    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (strcmp(arr[mid].key, x) == 0)
            return mid;

        if (strcmp(arr[mid].key, x) < 0)
            l = mid + 1;
        else
            r = mid - 1;
    }

    return -1;
}

int c_search(Element arr[], int size, const char *x) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(arr[i].key, x) == 0)
            return arr[i].value;
    }

    return -1;
}

int main() {
    Element arr[SIZE];
    int i;
    char str[20];

    for (i = 0; i < SIZE; i++) {
        sprintf(arr[i].key, "Key%d", i + 1);
        arr[i].value = i + 1;
    }

    printf("Enter the key to search: ");
    scanf("%s", str);

    int result = binary_search(arr, 0, SIZE - 1, str);

    if (result != -1) {
        printf("Found in binary search: Key %s with value %d\n", str, arr[result].value);
    } else {
        result = c_search(arr, SIZE, str);

        if (result != -1) {
            printf("Found in C search: Key %s with value %d\n", str, result);
        } else {
            printf("Not found!\n");
        }
    }

    return 0;
}