//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Define a struct for the data
typedef struct {
    int x;
    int y;
} Data;

// Define a function to calculate the distance between two points
int calculate_distance(Data* point1, Data* point2) {
    int dx = point1->x - point2->x;
    int dy = point1->y - point2->y;
    return dx * dx + dy * dy;
}

// Define a function to sort an array of data
void sort_data(Data* data, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (calculate_distance(data + i, data + j) < calculate_distance(data + j, data + i)) {
                Data temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
}

// Define a function to print an array of data
void print_data(Data* data, int size) {
    for (int i = 0; i < size; i++) {
        printf("(%d, %d)\n", data[i].x, data[i].y);
    }
}

// Define the main function
int main() {
    // Define the data to be sorted
    Data data[] = { {1, 2}, {4, 6}, {3, 5}, {8, 9}, {7, 10} };
    int size = sizeof(data) / sizeof(data[0]);

    // Sort the data
    sort_data(data, size);

    // Print the sorted data
    printf("Sorted data:\n");
    print_data(data, size);

    return 0;
}