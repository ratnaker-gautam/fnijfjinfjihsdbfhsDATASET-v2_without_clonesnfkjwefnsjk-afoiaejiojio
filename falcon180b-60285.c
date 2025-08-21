//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string using run-length encoding
char* compress(char* input) {
    int i = 0, j = 0;
    int count = 1;
    char* output = malloc(strlen(input) * 2 + 1); // Allocate memory for output string
    output[0] = '\0'; // Initialize output string as empty
    
    while (input[i]) {
        if (input[i] == input[i+1]) { // Check if current character is the same as the next
            count++;
        } else {
            sprintf(&output[j], "%d%c", count, input[i]); // Append count and character to output string
            j += strlen(&output[j]); // Update index
            count = 1; // Reset count
        }
        i++;
    }
    
    sprintf(&output[j], "%d%c", count, input[i-1]); // Append count and last character to output string
    j += strlen(&output[j]); // Update index
    
    output[j] = '\0'; // Add null terminator to output string
    
    return output;
}

// Function to decompress a string using run-length encoding
char* decompress(char* input) {
    int i = 0, j = 0;
    char* output = malloc(strlen(input) + 1); // Allocate memory for output string
    output[0] = '\0'; // Initialize output string as empty
    
    while (input[i]) {
        if (isdigit(input[i])) { // Check if current character is a digit
            int count = 0;
            while (isdigit(input[i])) {
                count = count * 10 + input[i] - '0'; // Convert digit to integer
                i++;
            }
            output[j++] = input[i++]; // Append character to output string
            while (count-- > 0) {
                output[j++] = output[j-1]; // Append character to output string
            }
        } else {
            output[j++] = input[i++]; // Append character to output string
        }
    }
    
    output[j] = '\0'; // Add null terminator to output string
    
    return output;
}

int main() {
    char* input = "aaabbbbbcc";
    char* compressed = compress(input);
    char* decompressed = decompress(compressed);
    
    printf("Input: %s\n", input);
    printf("Compressed: %s\n", compressed);
    printf("Decompressed: %s\n", decompressed);
    
    free(compressed);
    free(decompressed);
    
    return 0;
}