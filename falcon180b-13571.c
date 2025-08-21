//Falcon-180B DATASET v1.0 Category: Text processing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000

typedef struct {
    char *line;
    int line_num;
} Line;

Line lines[MAX_NUM_LINES];
int num_lines = 0;

void add_line(char *line, int line_num) {
    if (num_lines >= MAX_NUM_LINES) {
        fprintf(stderr, "Error: Maximum number of lines reached\n");
        exit(1);
    }
    lines[num_lines].line = strdup(line);
    lines[num_lines].line_num = line_num;
    num_lines++;
}

void print_lines() {
    for (int i = 0; i < num_lines; i++) {
        printf("%d: %s\n", lines[i].line_num, lines[i].line);
    }
}

void free_lines() {
    for (int i = 0; i < num_lines; i++) {
        free(lines[i].line);
    }
    num_lines = 0;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int line_num = 1;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open input file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        add_line(line, line_num);
        line_num++;
    }

    fclose(fp);

    print_lines();

    free_lines();

    return 0;
}