//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: future-proof
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

// Define a struct for the data we'll be working with
typedef struct {
    uint32_t id;
    char name[16];
    float value;
} Data;

// Function prototypes
void generate_data(Data* data, int count);
void sort_data(Data* data, int count);
void print_data(Data* data, int count);

int main() {
    int count = 1000000;
    Data* data = malloc(sizeof(Data) * count);
    if (data == NULL) {
        printf("Error: Failed to allocate memory\n");
        return 1;
    }

    generate_data(data, count);
    sort_data(data, count);
    print_data(data, count);

    free(data);
    return 0;
}

// Generate random data
void generate_data(Data* data, int count) {
    for (int i = 0; i < count; i++) {
        data[i].id = rand() % 100000;
        sprintf(data[i].name, "Name_%d", i);
        data[i].value = (float)rand() / RAND_MAX;
    }
}

// Sort the data by ID in ascending order
void sort_data(Data* data, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (data[i].id > data[j].id) {
                Data temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
}

// Print the sorted data
void print_data(Data* data, int count) {
    printf("Sorted Data:\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s, Value: %.2f\n", data[i].id, data[i].name, data[i].value);
    }
}