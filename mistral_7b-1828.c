//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define KEY 0xCAFEBABE
#define SHIFT_AMOUNT 3

typedef struct {
    int size;
    char *data;
} FileData;

void ShiftEncrypt(char *input, int length) {
    int i;
    for (i = 0; i < length; i++) {
        input[i] = (input[i] + SHIFT_AMOUNT + KEY) % 256;
    }
}

int main(int argc, char **argv) {

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int file_size;
    int fd = open(filename, O_RDWR);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    struct stat file_stat;
    if (fstat(fd, &file_stat) == -1) {
        perror("Error getting file size");
        close(fd);
        return 1;
    }

    file_size = file_stat.st_size;
    char *file_buffer = (char *)malloc(file_size);
    if (file_buffer == NULL) {
        perror("Error allocating memory for file buffer");
        close(fd);
        return 1;
    }

    ssize_t bytes_read = read(fd, file_buffer, file_size);
    if (bytes_read != file_size) {
        perror("Error reading file");
        free(file_buffer);
        close(fd);
        return 1;
    }

    close(fd);

    FileData encrypted_data;
    encrypted_data.size = file_size;
    encrypted_data.data = (char *)malloc(file_size);

    ShiftEncrypt(file_buffer, file_size);

    fd = open(filename, O_WRONLY);
    if (fd == -1) {
        perror("Error opening file for writing");
        free(file_buffer);
        free(encrypted_data.data);
        return 1;
    }

    ssize_t bytes_written = write(fd, encrypted_data.data, file_size);
    if (bytes_written != file_size) {
        perror("Error writing encrypted data to file");
        free(file_buffer);
        free(encrypted_data.data);
        close(fd);
        return 1;
    }

    close(fd);

    printf("File %s encrypted successfully.\n", filename);

    free(file_buffer);
    free(encrypted_data.data);

    return 0;
}