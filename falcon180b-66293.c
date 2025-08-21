//Falcon-180B DATASET v1.0 Category: File handling ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 10000

typedef struct {
    char line[MAX_LINE_LENGTH];
    int line_num;
} Line;

void read_lines_from_file(FILE *file, Line lines[], int num_lines) {
    int i = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL && i < num_lines) {
        strcpy(lines[i].line, line);
        lines[i].line_num = i + 1;
        i++;
    }
}

void write_lines_to_file(FILE *file, Line lines[], int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        fprintf(file, "%d: %s\n", lines[i].line_num, lines[i].line);
    }
}

void reverse_lines_in_file(FILE *file) {
    Line lines[MAX_NUM_LINES];
    int num_lines = 0;
    read_lines_from_file(file, lines, MAX_NUM_LINES);
    for (int i = 0; i < num_lines / 2; i++) {
        Line temp = lines[i];
        lines[i] = lines[num_lines - i - 1];
        lines[num_lines - i - 1] = temp;
    }
    rewind(file);
    write_lines_to_file(file, lines, num_lines);
}

int main() {
    FILE *file = fopen("example.txt", "r+");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    reverse_lines_in_file(file);
    fclose(file);
    return 0;
}