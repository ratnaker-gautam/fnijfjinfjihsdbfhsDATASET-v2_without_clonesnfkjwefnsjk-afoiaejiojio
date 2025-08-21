//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

// Function prototypes
void compress(const char *input, char *output);
void decompress(const char *input, char *output);
void print_usage(const char *prog_name);

// Main function
int main(int argc, char *argv[]) {
    char input[MAX_INPUT_SIZE];
    char compressed[MAX_INPUT_SIZE];
    char decompressed[MAX_INPUT_SIZE];

    if (argc != 2) {
        print_usage(argv[0]);
        return 1;
    }

    // Read input from file or stdin
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    
    fread(input, sizeof(char), MAX_INPUT_SIZE, file);
    fclose(file);

    // Compress the input
    compress(input, compressed);
    printf("Compressed Output: %s\n", compressed);

    // Decompress the output back to original input for verification
    decompress(compressed, decompressed);
    printf("Decompressed Output: %s\n", decompressed);

    // Validate if decompression was successful
    if (strcmp(input, decompressed) == 0) {
        printf("Decompression successful! The original input is restored.\n");
    } else {
        printf("Decompression failed! The original input was not restored.\n");
    }

    return 0;
}

// Compress function that performs a simple RLE compression
void compress(const char *input, char *output) {
    int count = 1, j = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            output[j++] = input[i];
            output[j++] = count + '0'; // converting integer count to char
            count = 1;
        }
    }
    output[j] = '\0'; // null-terminate the compressed output
}

// Decompress function that reverses the RLE compression
void decompress(const char *input, char *output) {
    int j = 0;

    for (int i = 0; input[i] != '\0'; i += 2) {
        char current_char = input[i];
        int count = input[i + 1] - '0'; // converting char count back to integer

        for (int k = 0; k < count; k++) {
            output[j++] = current_char;
        }
    }
    output[j] = '\0'; // null-terminate the decompressed output
}

// Function to print usage of the program
void print_usage(const char *prog_name) {
    printf("Usage: %s <input_file>\n", prog_name);
    printf("Compresses the content of the input file using a simple Run-Length Encoding (RLE) method.\n");
}