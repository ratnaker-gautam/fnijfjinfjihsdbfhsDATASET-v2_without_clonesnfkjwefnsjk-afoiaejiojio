//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_LINE_LENGTH 100
#define BUFFER_SIZE 4096

void print_error_and_exit(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    char *filename = "nonexistent_file.txt";
    char line[MAX_LINE_LENGTH];
    char *buffer;
    size_t buffer_size;
    FILE *file;
    ssize_t bytes_read;
    int ch;

    printf("Starting program...\n");

    file = fopen(filename, "r");
    if (file == NULL) {
        print_error_and_exit("Could not open file: ");
    }

    buffer_size = BUFFER_SIZE;
    buffer = malloc(buffer_size);
    if (buffer == NULL) {
        fclose(file);
        print_error_and_exit("Could not allocate memory: ");
    }

    while ((bytes_read = getline(&line, sizeof(line), file)) != -1) {
        size_t len = strlen(line);
        if (len >= MAX_LINE_LENGTH) {
            printf("Warning: line too long - truncated: %s\n", line);
            len = MAX_LINE_LENGTH - 1;
            line[len] = '\0';
        }

        if ((ch = getc(file)) != EOF) {
            printf("Error: unexpected character after line: %s - %c\n", line, ch);
            free(buffer);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        strncat(buffer, line, buffer_size - strlen(buffer) - 1);
        if (strlen(buffer) + len + 1 >= buffer_size) {
            buffer_size *= 2;
            buffer = realloc(buffer, buffer_size);
            if (buffer == NULL) {
                free(buffer);
                fclose(file);
                print_error_and_exit("Could not reallocate memory: ");
            }
        }
    }

    fclose(file);
    free(buffer);

    printf("Program finished successfully.\n");

    return EXIT_SUCCESS;
}