//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

int num_lines = 0;
char lines[MAX_LINES][MAX_LINE_LENGTH];

int compare_lines(const void *a, const void *b) {
    char *line1 = (char*)a;
    char *line2 = (char*)b;
    int result = strcmp(line1, line2);
    if (result == 0) {
        printf("Duplicate line found: %s\n", line1);
    }
    return result;
}

void sort_lines() {
    qsort(lines, num_lines, MAX_LINE_LENGTH, compare_lines);
}

void print_lines() {
    for (int i = 0; i < num_lines; i++) {
        printf("%s\n", lines[i]);
    }
}

void read_file(FILE *file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (num_lines >= MAX_LINES) {
            printf("Error: Maximum number of lines reached.\n");
            exit(1);
        }
        strcpy(lines[num_lines], line);
        num_lines++;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    read_file(file);
    fclose(file);

    sort_lines();
    print_lines();

    return 0;
}