//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define KEY_SIZE 256

typedef struct {
    char key[KEY_SIZE];
} encryption_key;

void xor_encrypt(FILE *input, FILE *output, encryption_key key) {
    char input_byte, output_byte;
    while (fgetc(input) != EOF) {
        input_byte = fgetc(input);
        output_byte = input_byte ^ key.key[input_byte % KEY_SIZE];
        fputc(output_byte, output);
    }
}

void generate_key(encryption_key *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key->key[i] = 'A' + (rand() % 26);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    encryption_key key;
    generate_key(&key);

    FILE *input = fopen(argv[1], "rb");
    if (!input) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output = fopen(argv[2], "wb");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return 1;
    }

    xor_encrypt(input, output, key);

    fclose(input);
    fclose(output);

    return 0;
}