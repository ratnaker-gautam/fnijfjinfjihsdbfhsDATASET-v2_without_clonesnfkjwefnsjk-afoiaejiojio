//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <ctype.h>
#include <time.h>

#define KEY_SIZE 256
#define BLOCK_SIZE 16

void generate_key(char key[KEY_SIZE]) {
    int i;
    for(i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void xor_encrypt(char input[BLOCK_SIZE], char key[BLOCK_SIZE], char output[BLOCK_SIZE]) {
    int i;
    for(i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i];
    }
}

void xor_decrypt(char input[BLOCK_SIZE], char key[BLOCK_SIZE], char output[BLOCK_SIZE]) {
    int i;
    for(i = 0; i < BLOCK_SIZE; i++) {
        output[i] = input[i] ^ key[i];
    }
}

int main(int argc, char **argv) {
    if(argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    char input_key[KEY_SIZE];
    generate_key(input_key);

    int input_fd = open(argv[1], O_RDONLY);
    if(input_fd < 0) {
        perror("Error opening input file");
        return 1;
    }

    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if(output_fd < 0) {
        perror("Error creating output file");
        close(input_fd);
        return 1;
    }

    ssize_t bytes_read;
    char input_block[BLOCK_SIZE];
    char output_block[BLOCK_SIZE];
    char encrypt_key[BLOCK_SIZE];

    while((bytes_read = read(input_fd, input_block, BLOCK_SIZE)) > 0) {
        memcpy(encrypt_key, input_key, BLOCK_SIZE);
        xor_encrypt(input_block, encrypt_key, output_block);
        write(output_fd, output_block, BLOCK_SIZE);
    }

    close(input_fd);
    close(output_fd);

    printf("Encryption complete. Key used: ");
    int i;
    for(i = 0; i < KEY_SIZE; i += BLOCK_SIZE) {
        printf("%s", &input_key[i]);
        if(i + BLOCK_SIZE < KEY_SIZE)
            printf(" ");
    }
    printf("\n");

    return 0;
}