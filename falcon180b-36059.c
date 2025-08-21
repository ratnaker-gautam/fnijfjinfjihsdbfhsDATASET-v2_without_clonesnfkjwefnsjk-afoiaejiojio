//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

typedef struct {
    char *data;
    int length;
} Line;

void read_file(const char *filename, Line lines[], int *num_lines) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    int line_num = 0;
    char line_buffer[MAX_LINE_LENGTH];
    while (fgets(line_buffer, MAX_LINE_LENGTH, file)!= NULL) {
        lines[line_num].data = strdup(line_buffer);
        lines[line_num].length = strlen(line_buffer);
        line_num++;
    }

    fclose(file);

    *num_lines = line_num;
}

void print_lines(Line lines[], int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        printf("%d: %s\n", i + 1, lines[i].data);
    }
}

void free_lines(Line lines[], int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        free(lines[i].data);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    Line lines[MAX_LINES];
    int num_lines = 0;

    read_file(argv[1], lines, &num_lines);
    print_lines(lines, num_lines);

    free_lines(lines, num_lines);

    return 0;
}