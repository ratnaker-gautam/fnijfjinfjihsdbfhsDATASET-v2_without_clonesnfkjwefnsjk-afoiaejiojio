//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define KEY_SIZE 256
#define BUFFER_SIZE 1024

char key[KEY_SIZE];
unsigned char xor_key(unsigned char data, unsigned char key_byte) {
    return data ^ key_byte;
}

void generate_key(void) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = (unsigned char) rand() % 256;
    }
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int input_fd, output_fd, i;
    char buffer[BUFFER_SIZE];

    generate_key();

    input_fd = open(argv[1], O_RDONLY);
    if (input_fd < 0) {
        perror("Error opening input file");
        return 1;
    }

    output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_fd < 0) {
        perror("Error opening output file");
        close(input_fd);
        return 1;
    }

    ssize_t read_bytes;
    while ((read_bytes = read(input_fd, buffer, BUFFER_SIZE)) > 0) {
        for (i = 0; i < read_bytes; i++) {
            buffer[i] = xor_key(buffer[i], key[(int) (i % KEY_SIZE)]);
        }
        write(output_fd, buffer, read_bytes);
    }

    close(input_fd);
    close(output_fd);

    printf("File encrypted successfully.\n");

    return 0;
}