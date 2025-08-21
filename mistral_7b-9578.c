//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define KEY_SIZE 32
#define BLOCK_SIZE 16
#define IV_SIZE 16

typedef struct {
    unsigned char key[KEY_SIZE];
    unsigned char iv[IV_SIZE];
} keyiv_t;

void generate_keyiv(keyiv_t* keyiv) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        keyiv->key[i] = rand() % 256;
    }
    for (i = 0; i < IV_SIZE; i++) {
        keyiv->iv[i] = rand() % 256;
    }
}

void encrypt_block(unsigned char* plaintext, unsigned char* key, unsigned char* iv) {
    unsigned char encrypted_block[BLOCK_SIZE];
    int i;
    for (i = 0; i < BLOCK_SIZE; i++) {
        encrypted_block[i] = plaintext[i] ^ key[i % KEY_SIZE] ^ iv[i % IV_SIZE];
    }
    memcpy(plaintext, encrypted_block, BLOCK_SIZE);
}

void encrypt_file(const char* input_file, const char* output_file, keyiv_t keyiv) {
    int input_fd = open(input_file, O_RDONLY);
    int output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    ssize_t bytes_read;
    unsigned char buffer[BLOCK_SIZE];
    unsigned char key_copy[KEY_SIZE];
    unsigned char iv_copy[IV_SIZE];

    memcpy(key_copy, keyiv.key, KEY_SIZE);
    memcpy(iv_copy, keyiv.iv, IV_SIZE);

    while ((bytes_read = read(input_fd, buffer, BLOCK_SIZE)) > 0) {
        encrypt_block(buffer, key_copy, iv_copy);
        write(output_fd, buffer, BLOCK_SIZE);
    }

    close(input_fd);
    close(output_fd);
}

int main(int argc, char** argv) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    keyiv_t keyiv;
    generate_keyiv(&keyiv);

    encrypt_file(argv[1], argv[2], keyiv);

    printf("File encrypted with random key and IV.\n");

    return 0;
}