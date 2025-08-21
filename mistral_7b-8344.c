//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define KEY_SIZE 256
#define BLOCK_SIZE 64

void xor_key(unsigned char *plaintext, unsigned char key, int length) {
    int i;
    for (i = 0; i < length; i++)
        plaintext[i] ^= key;
}

void encrypt_file(FILE *input, FILE *output, unsigned char key) {
    char buffer[BLOCK_SIZE];
    int bytes_read;

    xor_key((unsigned char*)buffer, key, BLOCK_SIZE);

    while ((bytes_read = fread(buffer, sizeof(char), BLOCK_SIZE, input)) > 0) {
        fwrite(buffer, sizeof(char), bytes_read, output);
        fseek(input, bytes_read, SEEK_CUR);
        xor_key((unsigned char*)buffer, key, bytes_read);
        fwrite(buffer, sizeof(char), bytes_read, output);
    }
}

void decrypt_file(FILE *input, FILE *output, unsigned char key) {
    char buffer[BLOCK_SIZE];
    int bytes_read;

    while ((bytes_read = fread(buffer, sizeof(char), BLOCK_SIZE, input)) > 0) {
        int i;
        for (i = 0; i < bytes_read; i++) {
            buffer[i] ^= key;
        }
        fwrite(buffer, sizeof(char), bytes_read, output);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <input_file> <output_file> <key>\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "rb");
    if (input == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output = fopen(argv[2], "wb");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(input);
        return 1;
    }

    unsigned char key = strtoul(argv[3], NULL, 0);

    encrypt_file(input, output, key);
    fclose(input);
    fclose(output);

    printf("File encrypted successfully\n");

    // Decrypt the file
    FILE *input2 = fopen(argv[2], "rb");
    FILE *output2 = fopen("decrypted.bin", "wb");

    decrypt_file(input2, output2, key);
    fclose(input2);
    fclose(output2);

    printf("File decrypted successfully\n");

    return 0;
}