//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BLOCK_SIZE 512
#define FILE_NAME "corrupted.dat"
#define HEADER_SIZE 12

typedef struct {
    char magic[8];
    int file_size;
    char padding[4];
} Header;

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int fd, bytes_read, i;
    char buffer[BLOCK_SIZE];
    Header header;

    fd = open(FILE_NAME, O_RDWR);
    if (fd == -1) die("Could not open file.");

    lseek(fd, 0, SEEK_SET);
    bytes_read = read(fd, &header, HEADER_SIZE);
    if (bytes_read != HEADER_SIZE) die("Failed to read header.");

    if (memcmp(header.magic, "RECOVER", 7) != 0) {
        printf("File is not corrupted.\n");
        close(fd);
        exit(0);
    }

    printf("File is corrupted. Recovering data...\n");

    lseek(fd, header.file_size, SEEK_SET);
    for (i = 0; i < header.file_size; i += BLOCK_SIZE) {
        bytes_read = read(fd, buffer, BLOCK_SIZE);
        if (bytes_read <= 0) die("Error reading data.");

        write(STDOUT_FILENO, buffer, bytes_read);
    }

    close(fd);
    printf("Data recovery complete.\n");

    return 0;
}