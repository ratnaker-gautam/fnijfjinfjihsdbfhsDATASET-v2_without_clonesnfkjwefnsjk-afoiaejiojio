//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the checksum data
typedef struct {
    unsigned int checksum;
    int count;
} checksum_data_t;

// Function to calculate the checksum of a string
unsigned int calculate_checksum(char *string) {
    unsigned int checksum = 0;
    int i;

    // Iterate over the string and add the ASCII values of the characters to the checksum
    for (i = 0; i < strlen(string); i++) {
        checksum += (unsigned int)string[i];
    }

    // Return the checksum
    return checksum;
}

// Function to calculate the mean of an array of checksum data
double calculate_mean(checksum_data_t *data, int count) {
    double mean = 0.0;
    int i;

    // Calculate the sum of the checksums
    for (i = 0; i < count; i++) {
        mean += data[i].checksum;
    }

    // Calculate the mean
    mean /= count;

    // Return the mean
    return mean;
}

// Function to calculate the standard deviation of an array of checksum data
double calculate_standard_deviation(checksum_data_t *data, int count) {
    double standard_deviation = 0.0;
    double mean = calculate_mean(data, count);
    int i;

    // Calculate the sum of the squared differences between the checksums and the mean
    for (i = 0; i < count; i++) {
        standard_deviation += pow(data[i].checksum - mean, 2);
    }

    // Calculate the standard deviation
    standard_deviation = sqrt(standard_deviation / count);

    // Return the standard deviation
    return standard_deviation;
}

// Function to print the checksum data
void print_checksum_data(checksum_data_t *data, int count) {
    int i;

    // Print the checksums and counts
    for (i = 0; i < count; i++) {
        printf("Checksum: %u, Count: %d\n", data[i].checksum, data[i].count);
    }
}

// Main function
int main() {
    // Array of strings to calculate the checksums for
    char *strings[] = {"Hello", "World", "How", "Are", "You"};
    int num_strings = sizeof(strings) / sizeof(strings[0]);

    // Array to store the checksum data
    checksum_data_t data[num_strings];

    // Calculate the checksums and counts for each string
    for (int i = 0; i < num_strings; i++) {
        data[i].checksum = calculate_checksum(strings[i]);
        data[i].count = 1;
    }

    // Print the checksum data
    printf("Checksum Data:\n");
    print_checksum_data(data, num_strings);

    // Calculate the mean and standard deviation of the checksums
    double mean = calculate_mean(data, num_strings);
    double standard_deviation = calculate_standard_deviation(data, num_strings);

    // Print the mean and standard deviation
    printf("\nMean: %f\n", mean);
    printf("Standard Deviation: %f\n", standard_deviation);

    return 0;
}