//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

// Function prototypes
unsigned int calculate_checksum(const char *input);
void display_result(const char *input, unsigned int checksum);

int main() {
    char input[MAX_INPUT_SIZE];

    printf("🎉 Welcome to the Exciting Checksum Calculator! 🎉\n");
    printf("Please enter your string (max %d characters):\n", MAX_INPUT_SIZE - 1);
    
    // Getting user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Removing the newline character if present
        input[strcspn(input, "\n")] = '\0';

        unsigned int checksum = calculate_checksum(input);
        display_result(input, checksum);
    } else {
        printf("😱 Oops! An error occurred while reading your input.\n");
    }

    return 0;
}

// Function to calculate the checksum using a simple additive method
unsigned int calculate_checksum(const char *input) {
    unsigned int checksum = 0;
    size_t length = strlen(input);

    printf("🔍 Calculating the checksum for the input...\n");

    for (size_t i = 0; i < length; ++i) {
        checksum += (unsigned char)input[i];
    }

    // Return checksum as a modulus of 256 to fit in a byte range
    checksum %= 256;

    printf("✅ Checksum calculation complete!\n");
    return checksum;
}

// Function to display the result
void display_result(const char *input, unsigned int checksum) {
    printf("📝 Here is your input string: \"%s\"\n", input);
    printf("✅ The calculated checksum is: %u\n", checksum);
    printf("🥳 Thank you for using the Checksum Calculator! Have a great day! 🎈\n");
}