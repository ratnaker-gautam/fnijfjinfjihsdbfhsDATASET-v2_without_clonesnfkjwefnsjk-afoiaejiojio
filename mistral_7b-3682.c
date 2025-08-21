//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define KEY_SIZE 25
#define BLOCK_SIZE 64

typedef struct {
    unsigned char key[KEY_SIZE];
    unsigned char iv[BLOCK_SIZE];
} AES_KEY;

void generate_key(AES_KEY *key) {
    for (int i = 0; i < KEY_SIZE; ++i)
        key->key[i] = rand() % 256;
}

void generate_iv(AES_KEY *key) {
    for (int i = 0; i < BLOCK_SIZE; ++i)
        key->iv[i] = rand() % 256;
}

void xor_encrypt(unsigned char *plaintext, unsigned char *key, int len) {
    for (int i = 0; i < len; ++i)
        plaintext[i] ^= key[i % KEY_SIZE];
}

void caesar_cipher(unsigned char *text, int key) {
    for (int i = 0; i < strlen((char *)text); ++i) {
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = (text[i] + key - 'A') % 26 + 'A';
        else if (text[i] >= 'a' && text[i] <= 'z')
            text[i] = (text[i] + key - 'a') % 26 + 'a';
    }
}

void encrypt_file(const char *input_file, const char *output_file) {
    int fd_in = open(input_file, O_RDONLY);
    if (fd_in == -1) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    int fd_out = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_out == -1) {
        perror("Error opening output file");
        close(fd_in);
        exit(EXIT_FAILURE);
    }

    AES_KEY key;
    generate_key(&key);

    char buffer[BLOCK_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(fd_in, buffer, BLOCK_SIZE)) > 0) {
        xor_encrypt(buffer, key.key, bytes_read);
        caesar_cipher(buffer, 3);
        write(fd_out, buffer, bytes_read);
    }

    close(fd_in);
    close(fd_out);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    encrypt_file(argv[1], argv[2]);
    printf("File %s encrypted successfully.\n", argv[1]);

    return EXIT_SUCCESS;
}