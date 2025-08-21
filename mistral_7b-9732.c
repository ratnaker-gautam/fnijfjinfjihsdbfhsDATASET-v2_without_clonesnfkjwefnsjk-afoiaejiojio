//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BUF_SIZE 1024
#define FILENAME "corrupted_file"

int main() {
    int fd, bytes_read;
    char buffer[BUF_SIZE];
    char magic_number[5] = {"MIFX"};
    int signature_found = 0;
    off_t file_size;

    fd = open(FILENAME, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    file_size = lseek(fd, 0, SEEK_END);
    lseek(fd, 0, SEEK_SET);

    while (!signature_found && (bytes_read = read(fd, buffer, BUF_SIZE)) > 0) {
        if (strncmp(magic_number, buffer, 4) == 0) {
            signature_found = 1;
            printf("Signature found at offset %ld\n", ftell(fd) - bytes_read + sizeof(magic_number));
            break;
        }
    }

    if (!signature_found) {
        printf("File does not contain valid data\n");
        close(fd);
        return 1;
    }

    ftruncate(fd, file_size - ftell(fd) + sizeof(magic_number));
    lseek(fd, 0, SEEK_SET);

    printf("Data recovery in progress...\n");

    while (bytes_read = read(fd, buffer, BUF_SIZE)) {
        if (fwrite(buffer, bytes_read, 1, stdout) < bytes_read) {
            perror("Error writing to output");
            break;
        }
    }

    close(fd);

    printf("Data recovery complete.\n");

    return 0;
}