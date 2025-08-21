//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define KEY 0xDEADBEEF
#define SHIFT 3

void encrypt_name(char *name) {
    int i;
    for (i = 0; name[i]; i++) {
        if (isalpha(name[i])) {
            name[i] = (name[i] + SHIFT) % 26 + 'A';
        }
    }
}

void xor_file(int fd_in, int fd_out) {
    char buff[1024];
    while (read(fd_in, buff, sizeof(buff))) {
        xor_data(buff, sizeof(buff));
        write(fd_out, buff, sizeof(buff));
    }
}

void xor_data(void *data, size_t size) {
    char *buf = (char *) data;
    int i;
    for (i = 0; i < size; i++) {
        buf[i] ^= KEY;
    }
}

int main(int argc, char *argv[]) {
    int fd_in, fd_out;
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    encrypt_name(argv[1]);
    fd_in = open(argv[1], O_RDONLY);
    if (fd_in < 0) {
        perror("Error opening input file");
        return 1;
    }

    fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_out < 0) {
        perror("Error creating output file");
        close(fd_in);
        return 1;
    }

    xor_file(fd_in, fd_out);
    close(fd_in);
    close(fd_out);

    printf("File '%s' encrypted and saved as '%s'\n", argv[1], argv[2]);

    return 0;
}