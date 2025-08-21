//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress_recursive(const char *input, int index, char *output, int *output_index) {
    // Base case: When we reach the end of the input string
    if (input[index] == '\0') {
        output[*output_index] = '\0'; // Null terminate the output string
        return;
    }
    
    char current_char = input[index];
    int count = 0;

    // Count occurrences of current_char
    while (input[index] == current_char) {
        count++;
        index++;
    }

    // Write the current character to output
    output[*output_index] = current_char;
    (*output_index)++;
    
    // Write the count to output as a string
    int length = snprintf(output + (*output_index), 10, "%d", count); // Assume count won't exceed 10 digits
    *output_index += length;

    // Recursive call for the next different character
    compress_recursive(input, index, output, output_index);
}

void decompress_recursive(const char *input, int index, char *output, int *output_index) {
    // Base case: When we reach the end of the input string
    if (input[index] == '\0') {
        output[*output_index] = '\0'; // Null terminate the output string
        return;
    }
    
    char current_char = input[index];
    index++; // Move to the count

    // Extract the number (count of current_char)
    int count = 0;
    while (input[index] >= '0' && input[index] <= '9') {
        count = count * 10 + (input[index] - '0');
        index++;
    }

    // Fill output with current_char 'count' times
    for (int i = 0; i < count; i++) {
        output[*output_index] = current_char;
        (*output_index)++;
    }

    // Recursive call for the next pair
    decompress_recursive(input, index, output, output_index);
}

void compress(const char *input, char *output) {
    int output_index = 0;
    compress_recursive(input, 0, output, &output_index);
}

void decompress(const char *input, char *output) {
    int output_index = 0;
    decompress_recursive(input, 0, output, &output_index);
}

int main() {
    const char *text = "aaabbbcccaaa";
    char compressed[256]; // Buffer for compressed output
    char decompressed[256]; // Buffer for decompressed output

    // Compress the string
    compress(text, compressed);
    printf("Original: %s\n", text);
    printf("Compressed: %s\n", compressed);

    // Decompress the string
    decompress(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}