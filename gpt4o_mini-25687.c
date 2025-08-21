//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

/**
 * Function to calculate the checksum of the input string.
 * @param str The input string for which the checksum is to be calculated.
 * @return The calculated checksum.
 */
unsigned char calculate_checksum(const char *str) {
    unsigned long sum = 0;

    // Loop through each character in the string and sum their ASCII values
    while (*str) {
        sum += (unsigned char)(*str++);
    }

    // Return the checksum value within a byte range
    return (unsigned char)(sum % 256);
}

/**
 * Function to clear the input buffer.
 */
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * Function to print usage information.
 */
void print_usage() {
    printf("Checksum Calculator Usage:\n");
    printf("Enter a string to calculate its checksum.\n");
    printf("Type 'exit' to quit the program.\n");
}

int main() {
    char input[MAX_LENGTH];
    unsigned char checksum;

    printf("Welcome to the Checksum Calculator!\n");
    print_usage();

    while (1) {
        printf("\nEnter a string (max length %d characters): ", MAX_LENGTH - 1);
        if (fgets(input, MAX_LENGTH, stdin) == NULL) {
            fprintf(stderr, "Error reading input.\n");
            continue;
        }

        // Remove the newline character if it's present
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Checksum Calculator. Goodbye!\n");
            break;
        }

        // Calculate checksum for the input string
        checksum = calculate_checksum(input);
        
        // Display the resulting checksum
        printf("The checksum for the string \"%s\" is: %u (0x%02X)\n", input, checksum, checksum);
    }

    return 0;
}