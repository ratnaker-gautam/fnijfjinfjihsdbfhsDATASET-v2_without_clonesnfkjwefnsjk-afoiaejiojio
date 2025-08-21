//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

char lines[MAX_LINES][MAX_LINE_LENGTH];
int line_count = 0;

void add_line(char* line) {
    if (line_count >= MAX_LINES) {
        printf("Error: Maximum number of lines reached.\n");
        exit(1);
    }
    strcpy(lines[line_count], line);
    line_count++;
}

void read_file(FILE* file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        add_line(line);
    }
}

void print_lines() {
    for (int i = 0; i < line_count; i++) {
        printf("%s\n", lines[i]);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    read_file(file);
    fclose(file);

    print_lines();

    return 0;
}