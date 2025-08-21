//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

/**
 * Calculates the checksum of a given string using a simple algorithm.
 * The checksum is obtained by summing the ASCII values of each character
 * in the string and taking the modulus with 256.
 *
 * @param input The string for which the checksum is to be calculated.
 * @return The calculated checksum.
 */
unsigned char calculate_checksum(const char *input) {
    unsigned int sum = 0;

    // Traverse through each character in the input string.
    for (size_t i = 0; i < strlen(input); ++i) {
        sum += (unsigned char)input[i]; // Sum the ASCII values.
    }
    
    // Return the final checksum mod 256.
    return (unsigned char)(sum % 256);
}

/**
 * Displays a formatted message.
 * This function demonstrates string manipulation and formatted output.
 *
 * @param message The message to display.
 */
void display_message(const char *message) {
    printf("\n=== Checksum Calculator ===\n");
    printf("Message: %s\n", message);
    printf("===========================\n");
}

/**
 * Main function to run the checksum calculator.
 * It reads input from the user, calculates the checksum,
 * and displays the result.
 *
 * @return Exit status of the program.
 */
int main() {
    char input[MAX_INPUT_SIZE];
    
    // Display introductory message.
    display_message("Welcome to the Checksum Calculator!");

    // Prompt user for input.
    printf("Enter a string (up to %d characters): ", MAX_INPUT_SIZE - 1);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present.
        input[strcspn(input, "\n")] = 0;
        
        // Calculate the checksum for the input string.
        unsigned char checksum = calculate_checksum(input);
        
        // Display the result.
        printf("Calculated Checksum (0-255): %u\n", checksum);
    } else {
        perror("Error reading input");
        return EXIT_FAILURE;
    }

    printf("\nThank you for using the Checksum Calculator!\n");
    return EXIT_SUCCESS;
}