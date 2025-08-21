//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the checksum
unsigned char calculate_checksum(const char *data) {
    unsigned char checksum = 0;
    for (size_t i = 0; i < strlen(data); i++) {
        checksum ^= data[i]; // XOR each character
    }
    return checksum;
}

// Function to prompt the user for input
void prompt_user_for_data(char **data) {
    printf("Enter a string to calculate its checksum (type 'exit' to quit): ");
    size_t buffer_size = 256; // Initial buffer size
    *data = (char *)malloc(buffer_size);

    if (*data == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    // Get input from user
    while (1) {
        fgets(*data, buffer_size, stdin);

        // Remove newline character from fgets
        (*data)[strcspn(*data, "\n")] = '\0';

        // Check for exit condition
        if (strcmp(*data, "exit") == 0) {
            free(*data);
            return;
        }

        // Calculate and display checksum
        unsigned char checksum = calculate_checksum(*data);
        printf("Checksum of '%s' is: 0x%02X\n", *data, checksum);
        printf("Enter another string (or type 'exit' to quit): ");
    }
}

// Main function
int main() {
    char *data = NULL;

    printf("Checksum Calculator\n");
    printf("=====================\n");

    // Loop to continuously prompt for user input
    prompt_user_for_data(&data);

    printf("Thank you for using the Checksum Calculator!\n");
    return 0;
}