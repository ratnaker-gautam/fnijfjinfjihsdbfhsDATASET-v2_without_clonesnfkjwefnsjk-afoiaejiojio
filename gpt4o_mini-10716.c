//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(char *input, char *output) {
    int count;
    char last_char;
    
    // Initialize variables
    int input_length = strlen(input);
    output[0] = '\0';  // Initialize the output string
    
    for (int i = 0; i < input_length; i++) {
        last_char = input[i];
        count = 1;

        // Count occurrences of the character
        while (i + 1 < input_length && input[i + 1] == last_char) {
            count++;
            i++;
        }

        // Append the character and its count to the output string
        char buffer[15]; // Buffer to hold the count as a string
        sprintf(buffer, "%c%d", last_char, count);
        strcat(output, buffer);
    }
}

void decompress(char *input, char *output) {
    int output_index = 0;

    // Initialize variables
    int input_length = strlen(input);
    
    for (int i = 0; i < input_length; i++) {
        char char_val = input[i];
        i++;
        int count = 0;

        // Get the count of characters as an integer
        while (i < input_length && isdigit(input[i])) {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // Adjust for the outer loop increment
        
        // Append the character count to the output string
        for (int j = 0; j < count; j++) {
            output[output_index++] = char_val;
        }
    }
    output[output_index] = '\0';  // Null-terminate the output string
}

int main() {
    char input_string[100], compressed_string[200], decompressed_string[100];
    
    // User input
    printf("Enter a string to compress: ");
    fgets(input_string, sizeof(input_string), stdin);
    
    // Remove newline character
    input_string[strcspn(input_string, "\n")] = 0;

    // Compress the string
    compress(input_string, compressed_string);
    printf("Compressed string: %s\n", compressed_string);

    // Decompress the string
    decompress(compressed_string, decompressed_string);
    printf("Decompressed string: %s\n", decompressed_string);

    // Check if the original and decompressed strings are equal
    if (strcmp(input_string, decompressed_string) == 0) {
        printf("Decompression successful: original and decompressed strings are the same.\n");
    } else {
        printf("Decompression failed: original and decompressed strings are different.\n");
    }

    return 0;
}