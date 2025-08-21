//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform Run-Length Encoding
char* run_length_encode(const char* input) {
    int length = strlen(input);
    if (length == 0) return "";

    // Allocate memory to hold the encoded string, max size will be twice the input size
    char* encoded = malloc(length * 2 + 1);
    if (!encoded) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    int count = 1;
    int j = 0;

    for (int i = 1; i <= length; i++) {
        if (input[i] == input[i - 1] && i < length) {
            count++;
        } else {
            // Store character and its count
            j += snprintf(encoded + j, length * 2 + 1 - j, "%c%d", input[i - 1], count);
            count = 1; // Reset count
        }
    }
    
    return encoded; // Return the encoded string
}

// Function to perform Run-Length Decoding
char* run_length_decode(const char* input) {
    int length = strlen(input);
    if (length == 0) return "";

    // Allocate a large buffer for the decoded string
    char* decoded = malloc(length * 10 + 1); // Heuristic size assumption
    if (!decoded) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    int j = 0;

    for (int i = 0; i < length; i++) {
        char curr_char = input[i];
        i++;
        int count = 0;

        // Read the number that follows the character
        while (i < length && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // Compensate for extra increment in the for loop
        
        // Append the character 'count' times
        for (int k = 0; k < count; k++) {
            decoded[j++] = curr_char;
        }
    }
    
    decoded[j] = '\0'; // Null-terminate the decoded string
    return decoded;
}

int main() {
    const char* input_string = "aaabbcdddde"; // Example input
    printf("Original String: %s\n", input_string);

    // Perform Run-Length Encoding
    char* encoded_string = run_length_encode(input_string);
    printf("Encoded String: %s\n", encoded_string);

    // Perform Run-Length Decoding
    char* decoded_string = run_length_decode(encoded_string);
    printf("Decoded String: %s\n", decoded_string);

    // Clean up the allocated memory
    free(encoded_string);
    free(decoded_string);

    return 0;
}