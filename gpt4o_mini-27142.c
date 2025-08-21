//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

// Function to calculate checksum
unsigned char calculate_checksum(const char *input) {
    unsigned char sum = 0;
    while (*input) {
        sum ^= *input++; // XOR operation for checksum
    }
    return sum;
}

// Function to prompt user for a message with Sherlock Holmes flair
void input_message(char *buffer, size_t size) {
    printf("Ah, dear Watson! Pray tell, inscribe your message for me to analyze:\n");
    if (fgets(buffer, size, stdin) == NULL) {
        fprintf(stderr, "Input error occurred!\n");
        exit(EXIT_FAILURE);
    }
    
    // Remove the newline character, if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// Function to display the checksum
void display_checksum(const char *input, unsigned char checksum) {
    printf("\nThe perplexing message is: \"%s\"\n", input);
    printf("Upon analyzing the intricate nature of the characters,\n");
    printf("we find that the calculated checksum is: 0x%02X\n", checksum);
}

int main() {
    char input[MAX_INPUT_SIZE];
    unsigned char checksum;

    // Setting the stage for dramatic calculations
    printf("Welcome to the Chamber of Checksums, my astute friend!\n");
    printf("Let us unravel the mystery of digital data integrity.\n");

    // Get user input
    input_message(input, sizeof(input));

    // Calculate checksum
    checksum = calculate_checksum(input);

    // Display the checksum result
    display_checksum(input, checksum);

    // A dear reminder of the nature of mysteries
    printf("\nRemember, Watson: Digitally manifested enigmas await our scrutiny.\n");
    printf("May your keys never get lost in the fog of data misdirection!\n");

    return 0;
}