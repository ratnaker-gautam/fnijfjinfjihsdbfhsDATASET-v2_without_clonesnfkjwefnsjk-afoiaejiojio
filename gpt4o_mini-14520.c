//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compressString(char *input, char *output) {
    int count = 1;  // Initialize the count of characters
    int j = 0;      // Index for output string

    for (int i = 0; i < strlen(input); i++) {
        // Check if the current character is the same as the next
        if (input[i] == input[i + 1]) {
            count++;  // Increment the count for repetitions
        } else {
            // If the current character does not match the next, 
            // we append the character and its count to the output
            output[j++] = input[i];
            if (count > 1) {
                // Convert count to string and copy it to output
                j += sprintf(&output[j], "%d", count);
            }
            count = 1;  // Reset count for the new character
        }
    }
    output[j] = '\0';  // Null-terminate the output string
}

void decompressString(char *input, char *output) {
    int j = 0;  // Index for output string

    for (int i = 0; i < strlen(input); i++) {
        // Copy the character
        output[j++] = input[i];
        if (i + 1 < strlen(input) && isdigit(input[i + 1])) {
            // Here, we need to handle the repeated characters
            int count = 0;
            // Read the integer value for count
            while (isdigit(input[++i])) {
                count = count * 10 + (input[i] - '0');
            }
            // Repeat the last character 'count' times
            for (int c = 1; c < count; c++) {
                output[j++] = input[i - 1]; // Repeat last character
            }
            i--; // Adjust index to not skip over the last processed character
        }
    }
    output[j] = '\0';  // Null-terminate the output string
}

int main() {
    char input[100];          // Buffer for the input string
    char compressed[200];     // Buffer for the compressed string
    char decompressed[200];   // Buffer for the decompressed string

    printf("Welcome to the Exciting String Compressor!\n");
    printf("Please enter a string to compress: ");
    fgets(input, sizeof(input), stdin); // Read user input
    input[strcspn(input, "\n")] = 0;   // Remove newline character

    printf("Compressing the string: \"%s\"\n", input);
    compressString(input, compressed);
    printf("Compressed String: \"%s\"\n", compressed);

    printf("Decompressing the string: \"%s\"\n", compressed);
    decompressString(compressed, decompressed);
    printf("Decompressed String: \"%s\"\n", decompressed);

    return 0; // Celebrate successful execution!
}