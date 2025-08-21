//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

#define MAX_INPUT_SIZE 1024
#define MAX_FILENAME_SIZE 256

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    char input[MAX_INPUT_SIZE];
    char filename[MAX_FILENAME_SIZE];
    int fd;
    ssize_t read_bytes;

    printf("Enter a filename: ");
    fgets(filename, MAX_FILENAME_SIZE, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        die("open: ");
    }

    printf("Enter some text to write: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0';

    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size == (off_t) -1) {
        die("lseek: ");
    }

    if (write(fd, input, strlen(input) + 1) < 0) {
        die("write: ");
    }

    printf("Successfully wrote %s to %s.\n", input, filename);

    close(fd);

    read_bytes = read(fd, input, MAX_INPUT_SIZE);
    if (read_bytes == -1) {
        die("read: ");
    }

    printf("Contents of %s:\n", filename);
    printf("%s\n", input);

    unlink(filename);

    return EXIT_SUCCESS;
}