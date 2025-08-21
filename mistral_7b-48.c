//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 4096
#define MAX_FILE_SIZE 1024 * 1024 * 10

char *filename;
int fd;
char buffer[BLOCK_SIZE];
int bytes_read;
int file_size;

void sunshine_greeting() {
    printf("\n*****************************************\n");
    printf("*       Welcome to Sunshine Data Tool!   *\n");
    printf("*              Let's Recover!            *\n");
    printf("*****************************************\n");
}

void sunshine_error(char *message) {
    printf("\n%s\n", message);
    printf("Try again with a valid file path!\n");
    exit(1);
}

int sunshine_open_file(char *pathname) {
    fd = open(pathname, O_RDONLY);
    if (fd < 0) {
        sunshine_error("Could not open file!");
    }
    return fd;
}

int sunshine_file_size(int file_descriptor) {
    struct stat file_stat;
    if (fstat(file_descriptor, &file_stat) < 0) {
        sunshine_error("Error getting file size!");
    }
    file_size = file_stat.st_size;
    return file_size;
}

void sunshine_read_file(int file_descriptor) {
    int i = 0;
    while (i < file_size) {
        bytes_read = read(file_descriptor, buffer, BLOCK_SIZE);
        if (bytes_read < 0) {
            sunshine_error("Error reading file!");
        }
        i += bytes_read;
        write(STDOUT_FILENO, buffer, bytes_read);
    }
}

int main(int argc, char **argv) {
    sunshine_greeting();
    if (argc != 2) {
        sunshine_error("Please provide a valid file path as an argument!");
    }

    filename = argv[1];
    fd = sunshine_open_file(filename);
    file_size = sunshine_file_size(fd);

    printf("File Size: %ld bytes\n", file_size);

    sunshine_read_file(fd);

    close(fd);
    printf("\nData Recovery Complete!\n");
    return 0;
}