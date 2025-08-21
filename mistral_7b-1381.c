//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 4096
#define FILE_NAME "lost_file.dat"

typedef struct {
    char magic[4];
    int size;
} file_header;

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    int fd;
    file_header header;
    char buffer[BLOCK_SIZE];
    ssize_t bytes_read;
    off_t file_size;

    printf("*** The Phoenix Rises: A Tale of Data Resurrection ***\n");

    fd = open(FILE_NAME, O_RDONLY);
    if (fd == -1) die("open failed");

    bytes_read = read(fd, &header, sizeof(header));
    if (bytes_read != sizeof(header)) die("read header failed");

    if (memcmp(header.magic, "DATA", 4)) {
        printf("This is not a valid file.\n");
        close(fd);
        exit(1);
    }

    file_size = header.size;

    printf("File size: %ld bytes\n", file_size);

    lseek(fd, 0, SEEK_SET); // reset file pointer to the beginning

    while (file_size > 0) {
        bytes_read = read(fd, buffer, BLOCK_SIZE);
        if (bytes_read == -1) die("read failed");

        if (fwrite(buffer, bytes_read, 1, stdout) != 1) die("write failed");

        file_size -= bytes_read;
    }

    close(fd);
    printf("*** The Phoenix has risen, and the data lives on. ***\n");

    return 0;
}