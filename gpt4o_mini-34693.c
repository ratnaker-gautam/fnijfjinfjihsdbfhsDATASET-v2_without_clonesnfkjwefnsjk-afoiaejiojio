//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: visionary
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 256

// Function to calculate the checksum of a given input string
uint32_t calculate_checksum(const char *data) {
    uint32_t checksum = 0;
    size_t len = strlen(data);

    for (size_t i = 0; i < len; i++) {
        checksum += data[i];  // Add ASCII value of each character
        checksum ^= (checksum << 5);  // XOR with shifted value, a simple scramble
    }
    
    return checksum;  // Return final checksum value
}

// Function to display checksum result
void display_result(const char *data, uint32_t checksum) {
    printf("Data: \"%s\"\n", data);
    printf("Checksum: %u\n", checksum);
}

int main() {
    char input[MAX_BUFFER_SIZE];

    printf("Welcome to the Visionary Checksum Calculator!\n");
    printf("Enter a string (max %d characters), or 'exit' to quit:\n", MAX_BUFFER_SIZE - 1);

    while (1) {
        // Clear buffer before taking input
        memset(input, 0, sizeof(input));
        
        // Get user's input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        // Remove newline character inserted by fgets
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Checksum Calculator. Goodbye!\n");
            break;
        }

        // Calculate checksum for input
        uint32_t checksum = calculate_checksum(input);

        // Display the checksum result
        display_result(input, checksum);
    }

    return 0;
}