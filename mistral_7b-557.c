//MISTRAL-7B DATASET v1.0 Category: Modern Encryption ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define KEY_SIZE 16
#define IV_SIZE 16

void generate_key(unsigned char *key) {
    RAND_bytes(key, KEY_SIZE);
}

void generate_iv(unsigned char *iv) {
    RAND_bytes(iv, IV_SIZE);
}

void encrypt_file(const char *input_file, const char *output_file, const unsigned char *key, const unsigned char *iv) {
    int fd_input, fd_output;
    unsigned char buffer[BUFFER_SIZE];
    int len;
    AES_KEY aes_key;

    fd_input = open(input_file, O_RDONLY);
    fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd_input < 0 || fd_output < 0) {
        perror("Error opening files");
        exit(EXIT_FAILURE);
    }

    AES_set_encrypt_key(key, KEY_SIZE, &aes_key);

    generate_iv(iv);

    while ((len = read(fd_input, buffer, BUFFER_SIZE))) {
        AES_cbc_encrypt(buffer, buffer, len, &aes_key, iv, AES_ENCRYPT);
        write(fd_output, buffer, len);
    }

    close(fd_input);
    close(fd_output);
}

void print_key(const unsigned char *key) {
    int i;
    printf("Encryption key: ");
    for (i = 0; i < KEY_SIZE; i++) {
        printf("%02x ", key[i]);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <input_file> <output_file> <optional_key_print>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    unsigned char key[KEY_SIZE];
    unsigned char iv[IV_SIZE];

    generate_key(key);

    encrypt_file(argv[1], argv[2], key, iv);

    if (argc > 3 && strcmp(argv[3], "yes") == 0) {
        print_key(key);
    }

    return EXIT_SUCCESS;
}