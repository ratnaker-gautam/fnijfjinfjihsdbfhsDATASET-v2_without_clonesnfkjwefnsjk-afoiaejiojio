//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ELEMENTS 50
#define GARDEN_SIZE 10
#define WORD_SIZE 50

typedef struct {
    int id;
    char name[WORD_SIZE];
    float price;
} Element;

void print_element(Element e) {
    printf("%d. %s %.2f\n", e.id, e.name, e.price);
}

void swap(Element* a, Element* b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Element arr[], int n) {
    int i, j;
    bool swapped;
    for (i = 0; i < n - 1; i++) {
        swapped = false;
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].price > arr[j + 1].price) {
                swap(&arr[j], &arr[j + 1]);
                swapped = true;
            }
        }

        // If no two elements were swapped in the inner loop, then the array is already sorted
        if (!swapped) {
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Element garden[GARDEN_SIZE];

    printf("Welcome to the Bubble Sorting Garden!\n");

    // Fill the garden with random elements
    for (int i = 0; i < GARDEN_SIZE; i++) {
        garden[i].id = i + 1;
        sprintf(garden[i].name, "Flower %d", i + 1);
        garden[i].price = rand() % 100 + 50.0;
        printf("Planting %s with id %d and price %.2f...\n", garden[i].name, garden[i].id, garden[i].price);
    }

    printf("\nBefore sorting:\n");
    for (int i = 0; i < GARDEN_SIZE; i++) {
        print_element(garden[i]);
    }

    bubble_sort(garden, GARDEN_SIZE);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < GARDEN_SIZE; i++) {
        print_element(garden[i]);
    }

    return 0;
}