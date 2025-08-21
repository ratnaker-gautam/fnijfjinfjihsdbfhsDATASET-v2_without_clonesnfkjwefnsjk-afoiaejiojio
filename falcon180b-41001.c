//Falcon-180B DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char *line;
    int line_number;
} Line;

Line lines[MAX_NUM_LINES];
int num_lines = 0;

void add_line(char *line, int line_number) {
    if (num_lines >= MAX_NUM_LINES) {
        printf("Error: Maximum number of lines exceeded\n");
        exit(1);
    }
    lines[num_lines].line = strdup(line);
    lines[num_lines].line_number = line_number;
    num_lines++;
}

void print_lines() {
    for (int i = 0; i < num_lines; i++) {
        printf("%d: %s\n", lines[i].line_number, lines[i].line);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_number = 1;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        add_line(line, line_number);
        line_number++;
    }

    fclose(file);
    print_lines();

    return 0;
}