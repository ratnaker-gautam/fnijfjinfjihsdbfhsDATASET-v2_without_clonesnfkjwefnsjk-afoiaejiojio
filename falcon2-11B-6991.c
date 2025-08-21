//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to read data from a file and store it in an array
void read_data(const char* filename, int* data, int size) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }
    char buffer[256];
    int i = 0;
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        data[i++] = atoi(buffer);
        if (i == size) {
            break;
        }
    }
    fclose(file);
}

// Function to find the maximum value in an array
int find_max(int* data, int size) {
    int max = data[0];
    for (int i = 1; i < size; i++) {
        if (data[i] > max) {
            max = data[i];
        }
    }
    return max;
}

// Function to find the average value in an array
float find_avg(int* data, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    return (float)sum / size;
}

int main() {
    const char* filename = "data.txt";
    int data[100];
    int size = 100;

    // Read data from file and store it in an array
    read_data(filename, data, size);

    // Find the maximum value in the array
    int max = find_max(data, size);
    printf("Maximum value: %d\n", max);

    // Find the average value in the array
    float avg = find_avg(data, size);
    printf("Average value: %.2f\n", avg);

    return 0;
}