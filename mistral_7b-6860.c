//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME 1
#define BUFFER_SIZE 1024
#define ALPHABET_SIZE 26

void encrypt_char(char *input, int index) {
    char output;

    output = (*input + index) % ALPHABET_SIZE;

    if (output <= 'A' && *input >= 'A') {
        output += 'A';
    } else if (output <= 'z' && *input >= 'a') {
        output += 'a';
    }

    *input = output;
}

int main(int argc, char **argv) {
    FILE *input_file, *output_file;
    char *input_buffer;
    size_t buffer_size = BUFFER_SIZE;
    size_t bytes_read;

    if (argc != FILE_NAME + 1) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    input_file = fopen(argv[1], "rb");

    if (!input_file) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    input_buffer = malloc(buffer_size);

    if (!input_buffer) {
        perror("Error allocating memory for input buffer");
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    output_file = fopen(argv[1], "wb");

    if (!output_file) {
        perror("Error opening output file");
        free(input_buffer);
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    while ((bytes_read = fread(input_buffer, 1, buffer_size, input_file)) > 0) {
        for (size_t i = 0; i < bytes_read; ++i) {
            encrypt_char(input_buffer + i, 13);
        }

        fwrite(input_buffer, 1, bytes_read, output_file);
    }

    free(input_buffer);
    fclose(input_file);
    fclose(output_file);

    printf("File %s encrypted successfully.\n", argv[1]);

    return EXIT_SUCCESS;
}