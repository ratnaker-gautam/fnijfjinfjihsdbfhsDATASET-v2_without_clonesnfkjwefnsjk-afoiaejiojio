//Falcon-180B DATASET v1.0 Category: Sorting ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

// Struct to hold data
typedef struct {
    int data;
    int rank;
} Data;

// Function to compare data based on rank
int compare(const void *a, const void *b) {
    Data *data1 = (Data *)a;
    Data *data2 = (Data *)b;

    if (data1->rank > data2->rank) {
        return 1;
    } else if (data1->rank < data2->rank) {
        return -1;
    } else {
        return 0;
    }
}

// Function to generate random data
void generate_data(Data *data, int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        data[i].data = rand() % 100;
        data[i].rank = rand() % 100;
    }
}

// Function to print data
void print_data(Data *data, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d %d\n", data[i].data, data[i].rank);
    }
}

// Main function
int main() {
    Data data[MAX_SIZE];

    // Generate data
    generate_data(data, MAX_SIZE);

    // Print unsorted data
    printf("Unsorted Data:\n");
    print_data(data, MAX_SIZE);

    // Sort data
    qsort(data, MAX_SIZE, sizeof(Data), compare);

    // Print sorted data
    printf("\nSorted Data:\n");
    print_data(data, MAX_SIZE);

    return 0;
}