//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Function to print a message in a peaceful style
void print_message(char *message) {
    printf("\033[1;32m%s\033[0m\n", message);
}

// Function to check if a file exists
int file_exists(const char *filename) {
    struct stat file_stat;
    return stat(filename, &file_stat) == 0;
}

// Function to read a file line by line
void read_file(const char *filename) {
    FILE *file;
    char line[1024];

    file = fopen(filename, "r");
    if (file != NULL) {
        while (fgets(line, sizeof(line), file) != NULL) {
            printf("%s", line);
        }
        fclose(file);
    }
}

int main() {
    // Check if a file named "input.txt" exists
    if (file_exists("input.txt")) {
        print_message("A file named input.txt exists.");
        read_file("input.txt");
    } else {
        print_message("A file named input.txt does not exist.");
    }

    // Create a new file named "output.txt"
    int fd = open("output.txt", O_CREAT | O_WRONLY, 0644);

    if (fd > 0) {
        char *message = "Hello, World!";
        write(fd, message, strlen(message));
        close(fd);
        print_message("A new file named output.txt has been created and a message has been written to it.");
    } else {
        print_message("Failed to create a new file named output.txt.");
    }

    return 0;
}