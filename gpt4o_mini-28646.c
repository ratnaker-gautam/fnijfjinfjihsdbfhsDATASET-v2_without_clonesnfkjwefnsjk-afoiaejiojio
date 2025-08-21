//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

// Function to calculate the checksum of a given string
unsigned long calculate_checksum(const char* input) {
    unsigned long checksum = 0;
    while (*input) {
        checksum += (unsigned char)(*input); // Cast to unsigned char to avoid overflow
        input++;
    }
    return checksum;
}

// Function to get user input
void get_user_input(char* buffer, size_t size) {
    printf("Enter a string to calculate its checksum (max %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        // Remove newline character if present
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the checksum
void display_checksum(const char* input, unsigned long checksum) {
    printf("Checksum for input string \"%s\" is: %lu\n", input, checksum);
}

// Main function
int main() {
    char input[MAX_INPUT_SIZE];

    // Greet the user
    printf("Welcome to the Checksum Calculator!\n");
    printf("This program computes the checksum of a given string using a simple algorithm.\n\n");

    // Get the user input
    get_user_input(input, sizeof(input));

    // Calculate the checksum
    unsigned long checksum = calculate_checksum(input);

    // Display the checksum
    display_checksum(input, checksum);

    // Offer a retry option to the user
    char retry;
    do {
        printf("Would you like to calculate the checksum for another string? (y/n): ");
        retry = getchar();
        while(getchar() != '\n'); // Clear the input buffer
        
        if (retry == 'y' || retry == 'Y') {
            get_user_input(input, sizeof(input));
            checksum = calculate_checksum(input);
            display_checksum(input, checksum);
        } else if (retry == 'n' || retry == 'N') {
            printf("Thank you for using the Checksum Calculator! Goodbye!\n");
        } else {
            printf("Invalid response. Please enter 'y' or 'n'.\n");
        }
    } while (retry == 'y' || retry == 'Y');

    return 0;
}