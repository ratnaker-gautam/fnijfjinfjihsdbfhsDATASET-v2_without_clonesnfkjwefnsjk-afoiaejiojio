//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: statistical
/*
 * C Word Count Tool
 *
 * This program counts the number of words in a given text file.
 * It uses a statistical approach to determine the number of words in the file.
 *
 * Usage: ./word_count <input_file>
 *
 * Output: The number of words in the file.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Check if the input file is specified
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Open the input file
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    // Read the input file into a buffer
    char buffer[BUFFER_SIZE];
    size_t buffer_size = fread(buffer, 1, BUFFER_SIZE, input_file);

    // Count the number of words in the buffer
    int word_count = 0;
    for (int i = 0; i < buffer_size; i++) {
        if (buffer[i] == ' ' || buffer[i] == '\n') {
            word_count++;
        }
    }

    // Print the number of words
    printf("%d\n", word_count);

    // Close the input file
    fclose(input_file);

    return 0;
}