//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000

typedef struct {
    int value;
    char name[20];
} Element;

void print_array(Element array[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d: %s\n", array[i].value, array[i].name);
    }
}

void sort_by_name(Element array[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (strcmp(array[i].name, array[j].name) > 0) {
                Element temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
}

void sort_by_value(Element array[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (array[i].value > array[j].value) {
                Element temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
}

int main() {
    Element array[MAX_ELEMENTS];
    int size = 0;

    // Populate the array
    array[size++] = (Element) {.value = 10, .name = "Apple"};
    array[size++] = (Element) {.value = 20, .name = "Banana"};
    array[size++] = (Element) {.value = 30, .name = "Cherry"};
    array[size++] = (Element) {.value = 40, .name = "Date"};

    // Sort the array by name
    sort_by_name(array, size);
    print_array(array, size);

    // Sort the array by value
    sort_by_value(array, size);
    print_array(array, size);

    return 0;
}