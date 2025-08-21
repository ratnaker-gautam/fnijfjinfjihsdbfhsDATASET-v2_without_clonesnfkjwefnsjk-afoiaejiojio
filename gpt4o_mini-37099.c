//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to perform Run-Length Encoding Compression
void run_length_encode(const char *input, char *output) {
    int count;
    int index = 0;
    int len = strlen(input);

    for (int i = 0; i < len; i++) {
        // Count occurrences of the same character
        count = 1;
        while (i < len - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Store the character and its count in the output
        output[index++] = input[i];
        output[index++] = count + '0'; // Convert count to char
    }
    output[index] = '\0'; // Null terminate the output string
}

// Function to read input from the user
void read_input(char *input) {
    printf("Enter a string to compress (max %d characters): ", MAX_SIZE - 1);
    fgets(input, MAX_SIZE, stdin);

    // Remove newline character if present
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }
}

// Main function to demonstrate the RLE compression
int main() {
    char input[MAX_SIZE];
    char compressed[MAX_SIZE];

    // Reading input
    read_input(input);

    // Perform Run Length Encoding
    run_length_encode(input, compressed);

    // Display the results
    printf("\nOriginal String: %s\n", input);
    printf("Compressed String: %s\n", compressed);

    return 0;
}