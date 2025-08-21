//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_BUFFER_SIZE 1024
#define FILE_NAME "genius.txt"

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int fd, ret;
    char buffer[MAX_BUFFER_SIZE];
    char *data = "This is a line from the genius program.\n";
    mode_t mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;

    fd = open(FILE_NAME, O_CREAT | O_RDWR | O_TRUNC, mode);
    if (fd == -1) die("open");

    ret = write(fd, data, strlen(data) + 1);
    if (ret == -1) die("write");

    printf("Data written to file successfully.\n");

    int num_lines = 0;
    int ch;
    while ((ch = getc(fd)) != EOF) {
        if (ch == '\n') {
            num_lines++;
        }
    }
    rewind(fd); // Rewind the file pointer to the start of the file

    printf("Number of lines in the file: %d\n", num_lines);

    while (fgets(buffer, MAX_BUFFER_SIZE, fd) != NULL) {
        printf("%s", buffer);
    }

    close(fd);

    fd = open(FILE_NAME, O_RDONLY);
    if (fd == -1) die("open");

    while ((ch = getc(fd)) != EOF) {
        putchar(ch);
    }

    close(fd);

    printf("\nDeleting file...\n");
    unlink(FILE_NAME);

    return 0;
}