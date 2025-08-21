//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 1024

// Function prototype
uint32_t calculate_checksum(const char *input);

int main(int argc, char *argv[]) {
    char input[MAX_INPUT_SIZE];
    uint32_t checksum;
    
    // Displaying a welcome message
    printf("Welcome to the C Checksum Calculator!\n");
    printf("Enter a string to calculate its checksum (max %d characters):\n", MAX_INPUT_SIZE - 1);

    // Getting user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Removing trailing newline from input
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }

    // Calculate checksum
    checksum = calculate_checksum(input);

    // Displaying the calculated checksum
    printf("The checksum for the input string is: 0x%X\n", checksum);
    
    // Thanking the user
    printf("Thank you for using the C Checksum Calculator!\n");
    
    return EXIT_SUCCESS;
}

uint32_t calculate_checksum(const char *input) {
    uint32_t checksum = 0;
    
    // Iterating through each character in the input
    for (size_t i = 0; i < strlen(input); i++) {
        checksum += (unsigned char) input[i];  // Adding the ASCII value of each character
    }
    
    // Returning the final checksum
    return checksum;
}