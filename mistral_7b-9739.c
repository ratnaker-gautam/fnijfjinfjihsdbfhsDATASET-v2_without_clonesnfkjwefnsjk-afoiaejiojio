//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: ultraprecise
#include <stdio.h>
#include <stdint.h>
#include <string.h>

// Define constants
#define NUM_ELEMENTS 1000000
#define SIZE_OF_ELEMENT sizeof(uint64_t)
#define BYTE_SIZE_OF_ELEMENT SIZE_OF_ELEMENT * 8

// Define types
typedef struct {
    uint64_t value;
} Element;

// Define functions
void generate_array(Element* array);
void print_array(const Element* array, const size_t size);
void calculate_sum(const Element* array, Element* sum, const size_t size);

int main() {
    // Allocate memory for the array
    Element* array = (Element*) malloc(NUM_ELEMENTS * SIZE_OF_ELEMENT);

    if (array == NULL) {
        fprintf(stderr, "Error allocating memory\n");
        return 1;
    }

    // Initialize the array
    generate_array(array);

    // Calculate the sum of all elements
    Element sum = { 0 };
    calculate_sum(array, &sum, NUM_ELEMENTS);

    // Print the array and its sum
    printf("Array:\n");
    print_array(array, NUM_ELEMENTS);
    printf("Sum: %llu\n", sum.value);

    // Free memory
    free(array);

    return 0;
}

void generate_array(Element* array) {
    for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
        array[i] = (Element) { .value = i };
    }
}

void print_array(const Element* array, const size_t size) {
    printf("Index Value\n");
    for (size_t i = 0; i < size; ++i) {
        printf("%llu %llu\n", i, array[i].value);
    }
}

void calculate_sum(const Element* array, Element* sum, const size_t size) {
    for (size_t i = 0; i < size; ++i) {
        sum->value += array[i].value;
    }
}