//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform Run-Length Encoding
char* run_length_encode(const char* input) {
    // Initialize variables to store previous character and counts
    char previous = '\0';
    int count = 0;
    
    // Length of the input string
    size_t input_len = strlen(input);
    
    // Allocate memory to store the encoded result
    // Worst case: every character in input is unique (2 * input_len)
    char* encoded = malloc(2 * input_len + 1);
    if (!encoded) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    // Index for encoded string
    size_t index = 0;
    
    // Iterate through each character in the input
    for (size_t i = 0; i < input_len; i++) {
        // If the character is the same as previous, increment the count
        if (input[i] == previous) {
            count++;
        } else {
            // If this is not the first character, store the count and character
            if (count > 0) {
                index += sprintf(encoded + index, "%d%c", count, previous);
            }
            // Update previous character and reset count
            previous = input[i];
            count = 1; // Reset count for the new character
        }
    }
    
    // Handle last accumulated character
    if (count > 0) {
        index += sprintf(encoded + index, "%d%c", count, previous);
    }
    
    // Null terminate the encoded string
    encoded[index] = '\0';
    
    // Return the encoded string
    return encoded;
}

// Function to free the allocated memory for the encoded string
void clean_up(char* encoded) {
    free(encoded);
}

// Main function
int main() {
    // Sample input string
    const char* input_str = "aaabbbcccaaa";
    
    // Perform run-length encoding
    char* encoded_str = run_length_encode(input_str);
    
    // Output the original and compressed string
    printf("Original String: %s\n", input_str);
    printf("Encoded String: %s\n", encoded_str);
    
    // Clean up allocated memory
    clean_up(encoded_str);
    
    // Return success
    return 0;
}