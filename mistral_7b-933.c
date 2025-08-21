//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 100

typedef struct {
    int value;
    bool visited;
} Element;

void invasive_search(Element arr[], int target, int *position) {
    for (int i = 0; i < SIZE; i++) {
        if (!arr[i].visited && arr[i].value == target) {
            *position = i;
            arr[i].visited = true;
            return;
        }
        if (arr[i].value < target) {
            continue;
        }
        int j = i + 1;
        while (j < SIZE && arr[j].visited) {
            j++;
        }
        i = j;
    }
    *position = -1;
}

int main() {
    Element arr[SIZE];
    int target, position;

    for (int i = 0; i < SIZE; i++) {
        arr[i].value = i;
        arr[i].visited = false;
    }

    srand(time(NULL));
    for (int i = 0; i < SIZE / 2; i++) {
        int random_index = rand() % SIZE;
        swap(&arr[random_index], &arr[i]);
    }

    printf("Enter the target value: ");
    scanf("%d", &target);

    invasive_search(arr, target, &position);

    if (position == -1) {
        printf("The target value %d was not found in the array.\n", target);
    } else {
        printf("The target value %d was found at index %d.\n", target, position);
    }

    return 0;
}

void swap(Element* a, Element* b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}