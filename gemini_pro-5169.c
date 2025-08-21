//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ENCRYPT 1
#define DECRYPT 0

void print_usage(char *argv[]) {
    printf("Usage: %s <encrypt|decrypt> <key> <input_file> <output_file>\n", argv[0]);
    printf("Example:\n");
    printf("   %s encrypt \"This is a secret key\" input.txt output.txt\n", argv[0]);
    printf("   %s decrypt \"This is a secret key\" input.txt output.txt\n", argv[0]);
    exit(1);
}

int main(int argc, char *argv[]) {
    // Check if the number of arguments is correct
    if (argc != 5) {
        print_usage(argv);
    }

    // Parse the arguments
    int mode = strcmp(argv[1], "encrypt") == 0 ? ENCRYPT : DECRYPT;
    char *key = argv[2];
    char *input_file = argv[3];
    char *output_file = argv[4];

    // Read the input file
    FILE *input = fopen(input_file, "rb");
    if (input == NULL) {
        perror("fopen");
        exit(1);
    }
    fseek(input, 0, SEEK_END);
    long input_size = ftell(input);
    fseek(input, 0, SEEK_SET);
    char *input_data = (char *)malloc(input_size);
    if (input_data == NULL) {
        perror("malloc");
        exit(1);
    }
    fread(input_data, 1, input_size, input);
    fclose(input);

    // Create the output file
    FILE *output = fopen(output_file, "wb");
    if (output == NULL) {
        perror("fopen");
        exit(1);
    }

    // Encrypt or decrypt the data
    char *output_data = (char *)malloc(input_size);
    if (output_data == NULL) {
        perror("malloc");
        exit(1);
    }
    if (mode == ENCRYPT) {
        encrypt(input_data, input_size, key, output_data);
    } else {
        decrypt(input_data, input_size, key, output_data);
    }

    // Write to output file
    fwrite(output_data, 1, input_size, output);
    fclose(output);

    // Free the allocated memory
    free(input_data);
    free(output_data);

    return 0;
}

void encrypt(char *input, long input_size, char *key, char *output) {
    for (long i = 0; i < input_size; i++) {
        output[i] = input[i] ^ key[i % strlen(key)];
    }
}

void decrypt(char *input, long input_size, char *key, char *output) {
    for (long i = 0; i < input_size; i++) {
        output[i] = input[i] ^ key[i % strlen(key)];
    }
}