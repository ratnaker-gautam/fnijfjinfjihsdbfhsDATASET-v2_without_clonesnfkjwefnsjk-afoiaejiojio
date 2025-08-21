//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the checksum of a given data block
unsigned int calculate_checksum(unsigned char *data, size_t length) {
    unsigned int checksum = 0;
    
    for (size_t i = 0; i < length; ++i) {
        checksum += data[i];
    }
    
    return checksum;
}

// Function to display the calculated checksum
void display_checksum(unsigned int checksum) {
    printf("\n\n*** Hooray! The checksum has been calculated! ***\n");
    printf("The calculated checksum is: 0x%08X\n", checksum);
}

int main() {
    // Surprise, surprise! Let's read data from the user!
    char input[256];
    unsigned char *data;
    size_t length;
    
    printf("Welcome to the Surprise Checksum Calculator!\n");
    printf("Let's gather some data for checksum calculation.\n");
    
    // Get data input from the user
    printf("Please enter a string of text (max 255 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    size_t inputLength = strlen(input);
    if (inputLength > 0 && input[inputLength - 1] == '\n') {
        input[inputLength - 1] = '\0';
    }
    
    length = strlen(input);
    
    // Allocate memory for the data
    data = (unsigned char *)malloc(length);
    if (data == NULL) {
        fprintf(stderr, "Oops! Memory allocation failed.\n");
        return EXIT_FAILURE;
    }
    
    // Copy input string to the data for checksum calculation
    memcpy(data, input, length);
    
    // Surprise Checksum Calculation!
    unsigned int checksum = calculate_checksum(data, length);
    
    // Display the result
    display_checksum(checksum);
    
    // Free allocated memory
    free(data);
    
    // Closing statement with flair
    printf("\nThank you for using the Surprise Checksum Calculator!\n");
    printf("Remember, surprises are everywhere!\n");
    
    return EXIT_SUCCESS;
}