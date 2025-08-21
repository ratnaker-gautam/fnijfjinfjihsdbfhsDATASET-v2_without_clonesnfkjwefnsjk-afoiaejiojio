//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

// Function to calculate checksum
unsigned int calculate_checksum(const char *input) {
    unsigned int checksum = 0;
    for (size_t i = 0; i < strlen(input); i++) {
        checksum += (unsigned char)input[i]; // Summing ASCII values
    }
    return checksum;
}

// Function to clear the input buffer
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    char input[MAX_INPUT_SIZE];
    unsigned int checksum;

    printf("Welcome to the Checksum Calculator!\n");
    printf("Please enter a string (max %d characters):\n", MAX_INPUT_SIZE);
    
    // Read user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error reading input.\n");
        return EXIT_FAILURE;
    }
    
    // Remove trailing newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Calculate the checksum of the input string
    checksum = calculate_checksum(input);

    // Output the result
    printf("The checksum of the input string \"%s\" is: %u\n", input, checksum);
    
    // Ask if user wants to calculate another checksum
    char choice;
    while (1) {
        printf("Would you like to calculate another checksum? (y/n): ");
        choice = getchar();
        clear_input_buffer(); // Clear any extra characters in the buffer

        if (choice == 'y' || choice == 'Y') {
            printf("Please enter a new string:\n");
            if (fgets(input, sizeof(input), stdin) != NULL) {
                input[strcspn(input, "\n")] = '\0'; // Clean newline
                checksum = calculate_checksum(input);
                printf("The checksum of the input string \"%s\" is: %u\n", input, checksum);
            } else {
                printf("Error reading input.\n");
                return EXIT_FAILURE;
            }
        } else if (choice == 'n' || choice == 'N') {
            printf("Thank you for using the Checksum Calculator. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Please enter 'y' or 'n'.\n");
        }
    }

    return EXIT_SUCCESS;
}