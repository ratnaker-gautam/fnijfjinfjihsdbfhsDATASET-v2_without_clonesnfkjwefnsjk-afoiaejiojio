//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define KEY_SIZE 32
#define BLOCK_SIZE 16
#define IV_SIZE 16

unsigned char key[KEY_SIZE];
unsigned char iv[IV_SIZE];
unsigned char enc_key[KEY_SIZE];
unsigned char enc_iv[IV_SIZE];

void set_key(char* password) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = (unsigned char) password[i % strlen(password)];
        enc_key[i] = key[i] ^ 0x31;
    }
}

void set_iv() {
    int i;
    for (i = 0; i < IV_SIZE; i++) {
        iv[i] = (unsigned char) rand() % 256;
        enc_iv[i] = iv[i] ^ 0x31;
    }
}

void encrypt_file(char* input_file, char* output_file) {
    int fd_input, fd_output, i;
    unsigned char in_block[BLOCK_SIZE];
    unsigned char out_block[BLOCK_SIZE];
    unsigned char temp[BLOCK_SIZE];

    fd_input = open(input_file, O_RDONLY);
    fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    set_key("password");
    set_iv();

    while (read(fd_input, in_block, BLOCK_SIZE) > 0) {
        for (i = 0; i < BLOCK_SIZE; i++) {
            out_block[i] = in_block[i] ^ enc_key[i % KEY_SIZE] ^ iv[i % IV_SIZE] ^ enc_iv[i % IV_SIZE];
        }

        write(fd_output, out_block, BLOCK_SIZE);
    }

    close(fd_input);
    close(fd_output);
}

int main(int argc, char** argv) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    encrypt_file(argv[1], argv[2]);
    printf("File encrypted successfully!\n");

    return 0;
}