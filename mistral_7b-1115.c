//MISTRAL-7B DATASET v1.0 Category: Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_FILE_SIZE (1024 * 1024)

void createFile(const char *filename) {
    int fd = open(filename, O_CREAT | O_TRUNC | O_RDWR, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }
    close(fd);
    printf("File %s created with gratitude.\n", filename);
}

void writeToFile(const char *filename, const char *message) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }
    if (write(fd, message, strlen(message)) < 0) {
        perror("Error writing to file");
        exit(EXIT_FAILURE);
    }
    close(fd);
    printf("Message '%s' written to file %s with gratitude.\n", message, filename);
}

int main() {
    createFile("file.txt");
    char message[100] = "Thank you for using this program. We are grateful for your support.";
    writeToFile("file.txt", message);
    printf("Attempting to read the file:\n");
    int fd = open("file.txt", O_RDONLY);
    if (fd < 0) {
        perror("Error opening file for reading");
        exit(EXIT_FAILURE);
    }
    char buffer[MAX_FILE_SIZE];
    ssize_t bytesRead = read(fd, buffer, MAX_FILE_SIZE);
    if (bytesRead < 0) {
        perror("Error reading from file");
        exit(EXIT_FAILURE);
    }
    printf("File contents:\n%s\n", buffer);
    close(fd);
    printf("File closed with gratitude.\n");
    return EXIT_SUCCESS;
}