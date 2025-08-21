//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define MAX_PAGE_LINES 50

typedef struct {
    int page_number;
    int line_number;
} line_position_t;

void print_line(const char *line, line_position_t position) {
    int i;
    for (i = 0; i < position.line_number; i++) {
        printf("\n");
    }
    printf("%d | %s", position.page_number, line);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    line_position_t position = {1, 1};

    if (argc != 2) {
        printf("Usage: %s <file.txt>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        print_line(line, position);
        position.line_number++;
        if (position.line_number >= MAX_PAGE_LINES) {
            position.page_number++;
            position.line_number = 1;
        }
    }

    fclose(file);

    return 0;
}