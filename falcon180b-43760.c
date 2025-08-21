//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024 // Maximum size of input data

typedef struct {
    char *data; // Input data
    int size; // Size of input data
    unsigned char checksum; // Calculated checksum
} Data;

unsigned char calc_checksum(char *data, int size) {
    unsigned char checksum = 0;
    for (int i = 0; i < size; i++) {
        checksum ^= data[i];
    }
    return checksum;
}

int main() {
    Data input_data = {NULL, 0, 0};
    char buffer[MAX_SIZE];
    int bytes_read;
    FILE *file;

    // Open file for reading
    file = fopen("input.txt", "rb");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Read file into buffer
    bytes_read = fread(buffer, 1, MAX_SIZE, file);
    if (bytes_read <= 0) {
        printf("Error: Could not read file.\n");
        fclose(file);
        return 1;
    }

    // Set input data
    input_data.data = buffer;
    input_data.size = bytes_read;

    // Calculate checksum
    input_data.checksum = calc_checksum(buffer, bytes_read);

    // Print results
    printf("Input data:\n");
    for (int i = 0; i < input_data.size; i++) {
        printf("%02X ", input_data.data[i]);
    }
    printf("\n");

    printf("Checksum: %02X\n", input_data.checksum);

    // Close file
    fclose(file);

    return 0;
}