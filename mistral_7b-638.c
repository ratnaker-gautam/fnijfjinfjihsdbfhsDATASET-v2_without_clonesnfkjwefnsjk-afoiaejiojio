//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define MIN_VALUE -100
#define MAX_VALUE 100

typedef struct {
    int value;
    int visited;
} Element;

void initializeArray(Element arr[]);
void printArray(Element arr[]);
int mischievousMonkeySearch(Element arr[], int size, int target);

int main() {
    srand(time(NULL));
    Element arr[SIZE];

    initializeArray(arr);
    printArray(arr);

    int target;
    printf("Enter the target value: ");
    scanf("%d", &target);

    int result = mischievousMonkeySearch(arr, SIZE, target);

    if (result == -1) {
        printf("Target value not found!\n");
    } else {
        printf("Target value found at index %d!\n", result);
    }

    return 0;
}

void initializeArray(Element arr[]) {
    for (int i = 0; i < SIZE; i++) {
        arr[i].value = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        arr[i].visited = 0;
    }
}

void printArray(Element arr[]) {
    for (int i = 0; i < SIZE; i++) {
        printf("Element %d: %d\n", i, arr[i].value);
    }
}

int mischievousMonkeySearch(Element arr[], int size, int target) {
    int jumper = rand() % size;

    while (arr[jumper].value != target) {
        arr[jumper].visited = 1;

        if (arr[(jumper + rand() % size) % size].visited == 1) {
            for (int i = 0; i < size; i++) {
                if (arr[i].visited == 0) {
                    jumper = i;
                    break;
                }
            }
        } else {
            jumper = (jumper + rand() % size) % size;
        }
    }

    return jumper;
}