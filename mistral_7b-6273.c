//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 4096
#define ERROR_MESSAGE_LENGTH 256
#define BUFFER_SIZE 1024

typedef struct {
    char message[ERROR_MESSAGE_LENGTH];
    int count;
} Error;

bool is_error_line(char *line) {
    if (strstr(line, "ERROR:") || strstr(line, "FATAL:") || strstr(line, "CRIT:"))
        return true;
    return false;
}

Error *find_error(Error *errors, int *num_errors, char *message) {
    for (int i = 0; i < *num_errors; ++i) {
        if (strcmp(errors[i].message, message) == 0) {
            errors[i].count++;
            return &errors[i];
        }
    }

    Error new_error = {.message = {0}, .count = 1};
    strncpy(new_error.message, message, ERROR_MESSAGE_LENGTH);

    *num_errors += 1;
    Error *new_memory = realloc(errors, sizeof(Error) * (*num_errors));
    if (!new_memory) {
        fprintf(stderr, "Error: Out of memory\n");
        exit(EXIT_FAILURE);
    }
    errors = new_memory;

    return &errors[*num_errors - 1];
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: log_analyzer <log_file>\n");
        return EXIT_FAILURE;
    }

    int num_errors = 0;
    Error *errors = malloc(sizeof(Error));
    if (!errors) {
        fprintf(stderr, "Error: Out of memory\n");
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        free(errors);
        return EXIT_FAILURE;
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = 0;
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        char *line_start = buffer;
        char *line_end;
        while ((line_end = strpbrk(line_start, "\n"))) {
            *line_end = '\0';
            if (is_error_line(line_start)) {
                Error *error = find_error(errors, &num_errors, line_start);
            }
            line_start = line_end + 1;
        }
    }

    close(fd);

    printf("\nError analysis report:\n");
    printf("-----------------------\n");
    for (int i = 0; i < num_errors; ++i) {
        printf("%d. %s: %d occurrences\n", i + 1, errors[i].message, errors[i].count);
    }

    free(errors);
    return EXIT_SUCCESS;
}