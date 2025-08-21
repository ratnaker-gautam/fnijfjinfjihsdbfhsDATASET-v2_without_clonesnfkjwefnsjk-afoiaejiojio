//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    char *lines[MAX_NUM_LINES];
    int num_lines = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (num_lines >= MAX_NUM_LINES) {
            fprintf(stderr, "Too many lines in file\n");
            return EXIT_FAILURE;
        }
        lines[num_lines] = strdup(line);
        num_lines++;
    }

    fclose(file);

    int i, j;
    for (i = 0; i < num_lines; i++) {
        for (j = i + 1; j < num_lines; j++) {
            if (strcmp(lines[i], lines[j]) == 0) {
                printf("Duplicate line: %s", lines[i]);
            }
        }
    }

    for (i = 0; i < num_lines; i++) {
        free(lines[i]);
    }

    return EXIT_SUCCESS;
}