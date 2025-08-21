//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define KEY_SIZE 26
#define INPUT_FILE "input.txt"
#define OUTPUT_FILE "output.txt"

char key[KEY_SIZE];
char iv[KEY_SIZE];

void generate_key(void) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = (char)('A' + i);
        iv[i] = (char)('A' + (i + 5) % KEY_SIZE);
    }
}

void xor_encrypt(char *plaintext, char *ciphertext, size_t length) {
    for (size_t i = 0; i < length; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    generate_key();

    FILE *input_file = fopen(INPUT_FILE, "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output_file = fopen(OUTPUT_FILE, "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    char plaintext[256];
    char ciphertext[256];
    size_t bytes_read;

    while ((bytes_read = fread(plaintext, sizeof(char), sizeof(plaintext), input_file)) > 0) {
        xor_encrypt(plaintext, ciphertext, bytes_read);
        fwrite(ciphertext, sizeof(char), bytes_read, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}