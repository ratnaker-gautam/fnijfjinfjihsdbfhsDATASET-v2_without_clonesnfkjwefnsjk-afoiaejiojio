//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

void encrypt_block(char* input, char* output, char* key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt_block(char* input, char* output, char* key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
}

int main() {
    char input_file[100] = "input.txt";
    char output_file[100] = "output.txt";
    char key[KEY_SIZE] = "";

    generate_key(key);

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

    char input_buffer[BLOCK_SIZE] = "";
    char output_buffer[BLOCK_SIZE] = "";

    while (fread(input_buffer, 1, BLOCK_SIZE, input) == BLOCK_SIZE) {
        encrypt_block(input_buffer, output_buffer, key);
        fwrite(output_buffer, 1, BLOCK_SIZE, output);
    }

    if (ferror(input)) {
        printf("Error reading input file.\n");
        fclose(input);
        fclose(output);
        return 1;
    }

    fclose(input);
    fclose(output);

    printf("File encrypted successfully.\n");

    return 0;
}