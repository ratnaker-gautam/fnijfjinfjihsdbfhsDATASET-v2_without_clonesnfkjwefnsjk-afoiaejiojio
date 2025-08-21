//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the structure to store the data
typedef struct {
    int id;
    double value;
} data_t;

// Define an array to store the data
data_t data[100];

// Define the number of data points
int num_data = 0;

// Function to read the data from a file
void read_data(const char* file_name) {
    // Open the file in read mode
    FILE* file = fopen(file_name, "r");

    // Check if the file is open successfully
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", file_name);
        return;
    }

    // Read the data from the file
    char line[100];
    while (fgets(line, 100, file) != NULL) {
        // Extract the id and value from the line
        int id = atoi(line);
        double value = atof(line);

        // Add the data to the array
        data[num_data].id = id;
        data[num_data].value = value;

        // Increment the number of data points
        num_data++;
    }

    // Close the file
    fclose(file);
}

// Function to calculate the mean and standard deviation of the data
void calculate_stats(void) {
    // Calculate the mean of the data
    double mean = 0;
    for (int i = 0; i < num_data; i++) {
        mean += data[i].value;
    }
    mean /= num_data;

    // Calculate the standard deviation of the data
    double stddev = 0;
    for (int i = 0; i < num_data; i++) {
        stddev += (data[i].value - mean) * (data[i].value - mean);
    }
    stddev = sqrt(stddev / num_data);

    // Print the mean and standard deviation
    printf("Mean: %f\n", mean);
    printf("Standard Deviation: %f\n", stddev);
}

int main(void) {
    // Read the data from a file
    read_data("data.txt");

    // Calculate the stats
    calculate_stats();

    return 0;
}