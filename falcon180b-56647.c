//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LEN 32
#define BLOCK_LEN 16

void generate_key(char key[KEY_LEN]) {
    time_t t;
    time(&t);
    srand(t);

    int i;
    for (i = 0; i < KEY_LEN; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

void xor_block(char* block, char key[KEY_LEN]) {
    int i;
    for (i = 0; i < BLOCK_LEN; i++) {
        block[i] ^= key[i % KEY_LEN];
    }
}

void encrypt_file(FILE* input_file, FILE* output_file, char key[KEY_LEN]) {
    char block[BLOCK_LEN];
    while (fread(block, 1, BLOCK_LEN, input_file) == BLOCK_LEN) {
        xor_block(block, key);
        fwrite(block, 1, BLOCK_LEN, output_file);
    }
}

void decrypt_file(FILE* input_file, FILE* output_file, char key[KEY_LEN]) {
    char block[BLOCK_LEN];
    while (fread(block, 1, BLOCK_LEN, input_file) == BLOCK_LEN) {
        xor_block(block, key);
        fwrite(block, 1, BLOCK_LEN, output_file);
    }
}

int main() {
    char key[KEY_LEN];
    generate_key(key);

    char input_file[100] = "input.txt";
    char output_file[100] = "output.txt";

    FILE* input = fopen(input_file, "rb");
    if (input == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE* output = fopen(output_file, "wb");
    if (output == NULL) {
        printf("Error opening output file.\n");
        fclose(input);
        return 1;
    }

    printf("Encrypting file...\n");
    encrypt_file(input, output, key);
    fclose(input);
    fclose(output);

    printf("Decrypting file...\n");
    output = fopen(output_file, "rb");
    input = fopen(input_file, "wb");
    if (output == NULL || input == NULL) {
        printf("Error opening file.\n");
        fclose(input);
        fclose(output);
        return 1;
    }

    decrypt_file(output, input, key);

    fclose(input);
    fclose(output);

    printf("Done.\n");

    return 0;
}