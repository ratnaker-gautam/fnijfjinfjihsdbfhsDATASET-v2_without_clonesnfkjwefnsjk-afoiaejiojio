//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// To start our curious checksum journey, let’s define the maximum size for our input
#define MAX_SIZE 1024

// Function Prototype
unsigned long calculate_checksum(const char *input, size_t length);

int main() {
    char userInput[MAX_SIZE];
    printf("Welcome to the Curious Checksum Calculator!\n");
    printf("Enter some text (max %d characters): ", MAX_SIZE - 1);
    
    // Using fgets to safely read user input
    if (fgets(userInput, MAX_SIZE, stdin)) {
        // Calculate the length of the input string, excluding the newline character
        size_t length = 0;
        while (userInput[length] != '\0') {
            if (userInput[length] == '\n') {
                break; // Stop counting at newline character if present
            }
            length++;
        }

        // Calculating checksum 
        unsigned long checksum = calculate_checksum(userInput, length);

        // Display the result
        printf("Your input: \"%s\"\n", userInput);
        printf("Calculated Checksum: %lu\n", checksum);
    } else {
        printf("Failed to read input! Please try again.\n");
    }

    return 0;
}

// This function will take the input and length, and return a checksum value
unsigned long calculate_checksum(const char *input, size_t length) {
    unsigned long checksum = 0;

    // Intriguingly, we'll mix in some multiplication to make it more unique
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned long)(input[i] * (i + 1));
    }

    // Adding a twist: incorporating the length of input to the final checksum
    checksum += (unsigned long)length * 12345; // Magical number for a twist

    // Ensure the checksum fits within the range of an unsigned long
    return checksum;
}