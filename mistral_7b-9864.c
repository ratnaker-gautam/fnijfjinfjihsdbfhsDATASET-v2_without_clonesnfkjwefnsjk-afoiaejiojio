//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "data.bin"
#define NUM_ELEMENTS 10

typedef struct {
    int data;
    size_t size;
} DataElement;

void write_binary_file(const char *filename, DataElement *data, size_t num_elements) {
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }

    size_t size = sizeof(DataElement) * num_elements;
    fwrite(data, size, 1, file);
    fclose(file);
}

void read_binary_file(const char *filename, DataElement *data, size_t num_elements) {
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        perror("Error opening file for reading");
        exit(EXIT_FAILURE);
    }

    size_t size = sizeof(DataElement) * num_elements;
    fread(data, size, 1, file);
    fclose(file);
}

int main() {
    DataElement data[NUM_ELEMENTS];

    // Initialize data array with some values
    for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
        data[i].data = i * 2;
        data[i].size = sizeof(int);
    }

    // Write data to binary file
    write_binary_file(FILE_NAME, data, NUM_ELEMENTS);

    // Read data from binary file
    DataElement read_data[NUM_ELEMENTS];
    read_binary_file(FILE_NAME, read_data, NUM_ELEMENTS);

    // Compare read data with original data
    for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
        if (data[i].data != read_data[i].data) {
            printf("Error: Data does not match.\n");
            exit(EXIT_FAILURE);
        }
    }

    // Print read data
    printf("Data read from file:\n");
    for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
        printf("Element %d: %d\n", i, read_data[i].data);
    }

    return EXIT_SUCCESS;
}