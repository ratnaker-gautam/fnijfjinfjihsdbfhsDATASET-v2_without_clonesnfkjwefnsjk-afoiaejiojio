//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1024

char *lines[MAX_LINES];
int num_lines = 0;

void load_lines(FILE *stream) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stream)) {
        lines[num_lines] = strdup(line);
        num_lines++;
    }
}

void free_lines() {
    for (int i = 0; i < num_lines; i++) {
        free(lines[i]);
    }
}

void print_lines() {
    for (int i = 0; i < num_lines; i++) {
        printf("%s", lines[i]);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *stream = fopen(argv[1], "r");
    if (stream == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    load_lines(stream);
    fclose(stream);

    print_lines();
    free_lines();

    return EXIT_SUCCESS;
}