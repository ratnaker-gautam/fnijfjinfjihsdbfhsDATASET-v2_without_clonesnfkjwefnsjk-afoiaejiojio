//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define FILE_NAME "corrupted.dat"
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int fd;
    char buffer[BUFFER_SIZE];
    char recovered_data[1024];
    struct stat file_stat;
    off_t file_size;

    fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) die("Failed to open file!");

    if (fstat(fd, &file_stat) < 0) die("Failed to get file stats!");

    file_size = file_stat.st_size;

    printf("Attempting data recovery on %s (%ld bytes)\n", FILE_NAME, file_size);

    if (file_size <= 0) {
        printf("File is empty or does not exist!\n");
        close(fd);
        return 1;
    }

    if (lseek(fd, file_size - 1, SEEK_SET) < 0) die("Failed to move file pointer!");

    if (read(fd, buffer, 1) <= 0) {
        printf("Failed to read last byte from file!\n");
        close(fd);
        return 1;
    }

    if (buffer[0] != '\x00') {
        printf("Last byte is not 0x00, data might be corrupted!\n");
        close(fd);
        return 1;
    }

    if (lseek(fd, file_size - BUFFER_SIZE - 1, SEEK_SET) < 0) die("Failed to move file pointer!");

    if (read(fd, recovered_data, BUFFER_SIZE) <= 0) {
        printf("Failed to read last %ld bytes from file!\n", BUFFER_SIZE);
        close(fd);
        return 1;
    }

    printf("Recovered data:\n%s\n", recovered_data);

    close(fd);

    return 0;
}