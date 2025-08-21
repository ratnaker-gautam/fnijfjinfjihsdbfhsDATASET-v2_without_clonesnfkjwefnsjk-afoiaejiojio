//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 4096

void process_line(char *line) {
    size_t len = strlen(line);
    for (size_t i = 0; i < len; i++) {
        line[i] = (char)toupper((unsigned char)line[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.txt output.txt\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "r");
    if (!input) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return 1;
    }

    char *buffer = malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(input);
        fclose(output);
        return 1;
    }

    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, input)) > 0) {
        size_t i = 0;
        while (i < bytes_read) {
            size_t line_end = memchr(buffer + i, '\n', bytes_read - i);
            if (line_end) {
                process_line(buffer + i);
                fwrite(buffer + i, line_end - i + 1, 1, output);
                i += line_end - i + 1;
            } else {
                i += bytes_read - i;
            }
        }
    }

    free(buffer);
    fclose(input);
    fclose(output);

    return 0;
}