//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LEN 16
#define BLOCK_LEN 8

// Function to encrypt a block of data using a key
void encrypt_block(unsigned char *block, unsigned char *key) {
    int i, j;
    unsigned char temp;

    for (i = 0; i < BLOCK_LEN; i++) {
        for (j = 0; j < KEY_LEN; j++) {
            temp = block[i] ^ key[j];
            block[i] = temp;
        }
    }
}

// Function to decrypt a block of data using a key
void decrypt_block(unsigned char *block, unsigned char *key) {
    int i, j;
    unsigned char temp;

    for (i = 0; i < BLOCK_LEN; i++) {
        for (j = 0; j < KEY_LEN; j++) {
            temp = block[i] ^ key[j];
            block[i] = temp;
        }
    }
}

// Function to read a file into memory and encrypt it
void encrypt_file(char *filename, unsigned char *key) {
    FILE *file;
    unsigned char buffer[BLOCK_LEN];
    int bytes_read;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    while ((bytes_read = fread(buffer, 1, BLOCK_LEN, file)) > 0) {
        encrypt_block(buffer, key);
        fwrite(buffer, 1, BLOCK_LEN, stdout);
    }

    fclose(file);
}

// Function to read a file into memory and decrypt it
void decrypt_file(char *filename, unsigned char *key) {
    FILE *file;
    unsigned char buffer[BLOCK_LEN];
    int bytes_read;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    while ((bytes_read = fread(buffer, 1, BLOCK_LEN, file)) > 0) {
        decrypt_block(buffer, key);
        fwrite(buffer, 1, BLOCK_LEN, stdout);
    }

    fclose(file);
}

int main() {
    unsigned char key[KEY_LEN];
    int i;

    // Prompt the user for a key
    printf("Enter a 16-byte encryption key: ");
    for (i = 0; i < KEY_LEN; i++) {
        scanf("%02x", &key[i]);
    }

    // Encrypt a file
    printf("Enter the name of the file to encrypt: ");
    encrypt_file(stdin, key);

    // Decrypt the encrypted file
    printf("Enter the name of the encrypted file: ");
    decrypt_file(stdin, key);

    return 0;
}