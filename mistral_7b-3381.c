//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define FILE_NAME "curious_program.txt"
#define BUFFER_SIZE 1024

void reverse_buffer(char *buffer, int length) {
    int i = 0, j = length - 1;
    char temp;

    while (i < length / 2) {
        temp = buffer[i];
        buffer[i] = buffer[j];
        buffer[j] = temp;
        i++;
        j--;
    }
}

int main() {
    int file_fd, bytes_read, bytes_written;
    char buffer[BUFFER_SIZE];

    printf("Curiosity killed the cat, but it brought this program to life!\n");
    printf("Reversing the content of file: %s\n", FILE_NAME);

    if ((file_fd = open(FILE_NAME, O_RDWR)) == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    if ((bytes_read = read(file_fd, buffer, BUFFER_SIZE)) > 0) {
        reverse_buffer(buffer, bytes_read);
        lseek(file_fd, -bytes_read, SEEK_CUR);
    } else {
        perror("Error reading file");
        close(file_fd);
        exit(EXIT_FAILURE);
    }

    if ((bytes_written = write(file_fd, buffer, bytes_read)) != bytes_read) {
        perror("Error writing to file");
        close(file_fd);
        exit(EXIT_FAILURE);
    }

    close(file_fd);
    printf("File %s has been reversed!\n", FILE_NAME);

    return EXIT_SUCCESS;
}