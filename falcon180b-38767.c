//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_LINE_COUNT 1000

char *lines[MAX_LINE_COUNT];
int line_count = 0;

void add_line(char *line) {
    if (line_count >= MAX_LINE_COUNT) {
        printf("Error: Maximum number of lines reached.\n");
        exit(1);
    }
    lines[line_count++] = line;
}

void generate_art() {
    int longest_line_length = 0;
    for (int i = 0; i < line_count; i++) {
        int line_length = strlen(lines[i]);
        if (line_length > longest_line_length) {
            longest_line_length = line_length;
        }
    }

    for (int i = 0; i < line_count; i++) {
        char *line = lines[i];
        int line_length = strlen(line);
        int padding_length = longest_line_length - line_length;

        printf("%s", line);
        for (int j = 0; j < padding_length; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    while (fgets(input_buffer, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *line = strdup(input_buffer);
        add_line(line);
    }

    generate_art();

    for (int i = 0; i < line_count; i++) {
        free(lines[i]);
    }

    return 0;
}