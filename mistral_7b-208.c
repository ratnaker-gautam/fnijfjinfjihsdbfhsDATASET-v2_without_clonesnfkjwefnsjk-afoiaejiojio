//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define KEY 0xDEADBEEF

void encrypt_file(const char *filename) {
    int fd_in, fd_out;
    char buffer[4096];
    ssize_t read_bytes;
    off_t file_size;

    fd_in = open(filename, O_RDONLY);
    if (fd_in < 0) {
        perror("Error opening file for reading");
        return;
    }

    fd_out = open(filename, O_WRONLY | O_TRUNC | O_CREAT, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_out < 0) {
        perror("Error opening file for writing");
        close(fd_in);
        return;
    }

    file_size = lseek(fd_in, 0, SEEK_END);
    lseek(fd_in, 0, SEEK_SET);

    while ((read_bytes = read(fd_in, buffer, sizeof(buffer))) > 0) {
        for (int i = 0; i < read_bytes; i++) {
            buffer[i] ^= KEY;
        }
        write(fd_out, buffer, read_bytes);
    }

    close(fd_in);
    close(fd_out);

    printf("File '%s' encrypted successfully.\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    encrypt_file(argv[1]);

    return 0;
}