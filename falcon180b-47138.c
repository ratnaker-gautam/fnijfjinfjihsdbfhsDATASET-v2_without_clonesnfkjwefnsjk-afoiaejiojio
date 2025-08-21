//Falcon-180B DATASET v1.0 Category: Memory management ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Define a structure for our data
struct data {
    int id;
    char name[50];
    float value;
};

// Function to allocate memory for our data structure
struct data* create_data(int size) {
    struct data* data = (struct data*) malloc(size * sizeof(struct data));
    if (data == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }
    return data;
}

// Function to free memory allocated for our data structure
void delete_data(struct data* data, int size) {
    free(data);
    data = NULL;
}

// Function to print our data structure
void print_data(struct data* data, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("ID: %d, Name: %s, Value: %f\n", data[i].id, data[i].name, data[i].value);
    }
}

int main() {
    int size = 5;
    struct data* data = create_data(size);

    // Populate our data structure with some values
    data[0].id = 1;
    strcpy(data[0].name, "John");
    data[0].value = 100.50;

    data[1].id = 2;
    strcpy(data[1].name, "Jane");
    data[1].value = 200.75;

    data[2].id = 3;
    strcpy(data[2].name, "Bob");
    data[2].value = 300.00;

    data[3].id = 4;
    strcpy(data[3].name, "Alice");
    data[3].value = 400.25;

    data[4].id = 5;
    strcpy(data[4].name, "Charlie");
    data[4].value = 500.50;

    // Print our data structure
    printf("Our data structure:\n");
    print_data(data, size);

    // Free memory allocated for our data structure
    delete_data(data, size);

    return 0;
}