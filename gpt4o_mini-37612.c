//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: satisfied
#include <stdio.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

// Function to calculate checksum
unsigned char calculateChecksum(const char *input) {
    unsigned char checksum = 0; // Initialize checksum variable
    for (int i = 0; i < strlen(input); i++) {
        checksum ^= input[i]; // XOR each character to get the checksum
    }
    return checksum; // Return the calculated checksum
}

// Function to clear the input buffer
void clearInputBuffer() {
    while (getchar() != '\n');
}

// Main function
int main() {
    char input[MAX_INPUT_SIZE]; // Array to hold user input
    unsigned char checksum; // Variable to store the checksum value

    printf("****************************************\n");
    printf("* Welcome to the C Checksum Calculator! *\n");
    printf("****************************************\n\n");

    // Getting user input
    while (1) {
        printf("Please enter a string to calculate its checksum (or type 'exit' to quit): ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Thank you!\n");
            break;
        }

        // Calculate the checksum
        checksum = calculateChecksum(input);

        // Display the checksum result
        printf("Input String: \"%s\"\n", input);
        printf("Calculated Checksum: %02X\n", checksum);
        printf("========================================\n\n");
    }

    // End of the program
    return 0;
}