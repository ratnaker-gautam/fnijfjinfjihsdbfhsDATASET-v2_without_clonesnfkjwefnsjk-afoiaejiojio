//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 100
#define ELEMENT_SIZE 50

typedef struct {
    int id;
    char name[ELEMENT_SIZE];
} Person;

void swap(Person *a, Person *b) {
    Person temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void print_array(Person arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("ID: %d | Name: %s\n", arr[i].id, arr[i].name);
    }
}

int partition(Person arr[], int low, int high) {
    int pivot = arr[high].id;
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].id <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quick_sort(Person arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    Person elements[MAX_ELEMENTS];

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].id = rand() % 100;
        strcpy(elements[i].name, "");
        for (int j = 0; j < rand() % 15 + 5; j++) {
            elements[i].name[j] = rand() % 26 + 'a';
        }
        elements[i].name[ELEMENT_SIZE - 1] = '\0';
    }

    quick_sort(elements, 0, MAX_ELEMENTS - 1);
    print_array(elements, MAX_ELEMENTS);

    return 0;
}