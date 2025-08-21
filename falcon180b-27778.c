//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <limits.h>
#include <string.h>

#define MAX_SIZE 1000000
#define MAX_VALUE 1000000000

typedef struct {
    int value;
    int size;
} Node;

void init_array(Node* arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        arr[i].value = 0;
        arr[i].size = 0;
    }
}

void insert(Node* arr, int index, int value) {
    int i;
    for (i = index; i < MAX_SIZE; i++) {
        if (arr[i].value == 0) {
            arr[i].value = value;
            arr[i].size = 1;
            return;
        } else if (arr[i].value == value) {
            arr[i].size++;
            return;
        }
    }
}

int search(Node* arr, int value) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (arr[i].value == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    Node arr[MAX_SIZE];
    init_array(arr, MAX_SIZE);
    int n, i, j, value;
    printf("Enter the number of elements to be inserted: ");
    scanf("%d", &n);
    printf("Enter the elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &value);
        insert(arr, i, value);
    }
    printf("Enter the number of elements to be searched:\n");
    scanf("%d", &n);
    printf("Enter the elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &value);
        int index = search(arr, value);
        if (index == -1) {
            printf("%d not found\n", value);
        } else {
            printf("%d found at index %d\n", value, index);
        }
    }
    return 0;
}