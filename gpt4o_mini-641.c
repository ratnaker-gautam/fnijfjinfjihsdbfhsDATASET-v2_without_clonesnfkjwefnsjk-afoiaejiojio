//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// A function that computes the checksum of a given string
unsigned int computeChecksum(const char *data) {
    unsigned int checksum = 0;
    while (*data) {
        checksum += *data; // Adding ASCII value of each character to checksum
        data++;
    }
    return checksum; // Return final checksum result
}

// A function to print the checksum in hexadecimal format
void printHexChecksum(unsigned int checksum) {
    printf("Checksum (Hex): 0x%X\n", checksum);
}

// A function to print the checksum in decimal format
void printDecimalChecksum(unsigned int checksum) {
    printf("Checksum (Decimal): %u\n", checksum);
}

// Function to read input data from the user
char* readInputData() {
    char *buffer = malloc(256 * sizeof(char));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    printf("Enter the data to compute its checksum: ");
    fgets(buffer, 256, stdin);
    // Remove newline character if present
    buffer[strcspn(buffer, "\n")] = 0;
    return buffer; // Return the dynamic memory address of the string
}

// Function to free allocated memory for input string
void freeInputData(char *data) {
    free(data);
}

int main() {
    // Variable declaration
    char *inputData;
    
    // Reading user input
    inputData = readInputData();
    
    // Computing the checksum
    unsigned int checksum = computeChecksum(inputData);
    
    // Displaying the results
    printHexChecksum(checksum);
    printDecimalChecksum(checksum);
    
    // Free dynamically allocated memory
    freeInputData(inputData);
    
    return 0; // Indicating successful program execution
}