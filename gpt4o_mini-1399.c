//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 512
#define ITER 10000

// XOR cipher shift
void xorCipher(char *input, char *output, char *key) {
    for (int i = 0; i < SIZE; ++i) {
        output[i] = input[i] ^ key[i % strlen(key)];
    }
}

// Helper function to fill a buffer with random data
void fillRandomData(unsigned char *buffer, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        buffer[i] = rand() % 256;
    }
}

// Benchmarks performance of the encryption function
double benchmarkEncryption(char *data, char *key) {
    char output[SIZE];
    clock_t start = clock();
    for (int i = 0; i < ITER; ++i) {
        xorCipher(data, output, key);
    }
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

// Main function
int main() {
    srand(time(NULL));

    char key[] = "crypticKey!";
    unsigned char input[SIZE];
    fillRandomData(input, SIZE);
    
    printf("Input Data (Hex): ");
    for (int i = 0; i < SIZE; ++i) {
        printf("%02x ", input[i]);
    }
    printf("\n");

    // Allocate input buffer
    char *inputBuffer = (char*)malloc(SIZE * sizeof(char));
    if (inputBuffer == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }
    
    memcpy(inputBuffer, input, SIZE);

    // Output buffer
    char *outputBuffer = (char*)malloc(SIZE * sizeof(char));
    if (outputBuffer == NULL) {
        free(inputBuffer);
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    double timeTaken = benchmarkEncryption(inputBuffer, key);
    
    printf("Time Taken for %d encryptions: %f seconds\n", ITER, timeTaken);

    // Cipher output
    xorCipher(inputBuffer, outputBuffer, key);
    printf("Output Data (Hex): ");
    for (int i = 0; i < SIZE; ++i) {
        printf("%02x ", outputBuffer[i]);
    }
    printf("\n");

    // Free dynamically allocated memory
    free(inputBuffer);
    free(outputBuffer);

    return EXIT_SUCCESS;
}