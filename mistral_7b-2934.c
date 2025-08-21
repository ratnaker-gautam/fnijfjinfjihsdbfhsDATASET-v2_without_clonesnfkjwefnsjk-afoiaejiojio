//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define FILE_NAME "file.txt"
#define BUFFER_SIZE 1024
#define CHAR_SET_SIZE 256

typedef struct char_set {
    char symbol;
    int frequency;
} char_set_t;

char_set_t char_set[CHAR_SET_SIZE] = {0};

void process_file(int file_desc) {
    char buffer[BUFFER_SIZE] = {0};
    ssize_t bytes_read = 0;

    while ((bytes_read = read(file_desc, buffer, BUFFER_SIZE)) > 0) {
        for (int i = 0; i < CHAR_SET_SIZE; ++i) {
            if (buffer[bytes_read - 1] == char_set[i].symbol) {
                ++char_set[i].frequency;
                break;
            }
        }
    }

    if (bytes_read < 0) {
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }

    close(file_desc);
}

void print_char_set() {
    for (int i = 0; i < CHAR_SET_SIZE; ++i) {
        if (char_set[i].frequency > 0) {
            printf("%c : %d\n", char_set[i].symbol, char_set[i].frequency);
        }
    }
}

int main() {
    int file_desc = open(FILE_NAME, O_RDONLY);

    if (file_desc < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    process_file(file_desc);
    print_char_set();

    close(file_desc);

    return EXIT_SUCCESS;
}