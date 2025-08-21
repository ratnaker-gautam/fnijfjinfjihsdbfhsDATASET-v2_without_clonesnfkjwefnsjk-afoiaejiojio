//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DATA_SIZE 256

// Function to display the binary representation of a byte
void displayBinary(unsigned char byte) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (byte >> i) & 1);
    }
}

// Function to perform bitwise AND operation
void bitwiseAND(unsigned char *data, unsigned char mask, unsigned char *result) {
    for (int i = 0; i < DATA_SIZE; i++) {
        result[i] = data[i] & mask;
    }
}

// Function to perform bitwise OR operation
void bitwiseOR(unsigned char *data, unsigned char mask, unsigned char *result) {
    for (int i = 0; i < DATA_SIZE; i++) {
        result[i] = data[i] | mask;
    }
}

// Function to perform bitwise XOR operation
void bitwiseXOR(unsigned char *data, unsigned char mask, unsigned char *result) {
    for (int i = 0; i < DATA_SIZE; i++) {
        result[i] = data[i] ^ mask;
    }
}

// Function to calculate statistics
void calculateStatistics(unsigned char *data, int size, unsigned char *min, unsigned char *max, float *average) {
    *min = data[0];
    *max = data[0];
    unsigned int sum = 0;

    for (int i = 0; i < size; i++) {
        if (data[i] < *min) *min = data[i];
        if (data[i] > *max) *max = data[i];
        sum += data[i];
    }
    *average = (float)sum / size;
}

// Function to generate random data
void generateRandomData(unsigned char *data, int size) {
    srand(time(NULL)); 
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 256; // random byte
    }
}

int main() {
    unsigned char data[DATA_SIZE];
    unsigned char mask = 0xA5; // Mask for bit manipulation (10100101)
    unsigned char andResult[DATA_SIZE], orResult[DATA_SIZE], xorResult[DATA_SIZE];
    unsigned char minData, maxData;
    float avgData;

    // Generate random data
    generateRandomData(data, DATA_SIZE);

    printf("Original Data:\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        displayBinary(data[i]);
        printf(" ");
    }
    printf("\n\n");

    // Perform bitwise operations
    bitwiseAND(data, mask, andResult);
    bitwiseOR(data, mask, orResult);
    bitwiseXOR(data, mask, xorResult);

    // Display results of bitwise operations
    printf("Bitwise AND with mask (0xA5):\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        displayBinary(andResult[i]);
        printf(" ");
    }
    printf("\n\n");

    printf("Bitwise OR with mask (0xA5):\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        displayBinary(orResult[i]);
        printf(" ");
    }
    printf("\n\n");

    printf("Bitwise XOR with mask (0xA5):\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        displayBinary(xorResult[i]);
        printf(" ");
    }
    printf("\n\n");

    // Calculate statistics
    calculateStatistics(data, DATA_SIZE, &minData, &maxData, &avgData);
    printf("Statistics of the original data:\n");
    printf("Minimum: %d\n", minData);
    printf("Maximum: %d\n", maxData);
    printf("Average: %.2f\n", avgData);

    return 0;
}