//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the data block
#define DATA_SIZE 1024

// Function to generate random data
void generate_data(unsigned char *data, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 256;
    }
}

// Function to calculate the checksum
unsigned int calculate_checksum(unsigned char *data, int size) {
    unsigned int checksum = 0;
    for (int i = 0; i < size; i++) {
        checksum += data[i];
    }
    return checksum;
}

int main() {
    // Allocate memory for the data block
    unsigned char *data = (unsigned char *)malloc(DATA_SIZE);
    if (data == NULL) {
        printf("Error allocating memory for the data block\n");
        return 1;
    }

    // Generate random data
    generate_data(data, DATA_SIZE);

    // Calculate the checksum
    unsigned int checksum = calculate_checksum(data, DATA_SIZE);

    // Print the data block and the checksum
    printf("Data block:\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");

    printf("Checksum: %08X\n", checksum);

    // Free the memory allocated for the data block
    free(data);

    return 0;
}