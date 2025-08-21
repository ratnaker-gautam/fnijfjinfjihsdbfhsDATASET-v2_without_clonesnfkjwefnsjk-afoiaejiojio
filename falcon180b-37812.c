//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

char* lines[MAX_LINES];
int line_count = 0;

void add_line(char* line) {
    if (line_count >= MAX_LINES) {
        printf("Error: maximum number of lines reached.\n");
        return;
    }
    lines[line_count++] = strdup(line);
}

void print_lines() {
    for (int i = 0; i < line_count; i++) {
        printf("%d: %s\n", i + 1, lines[i]);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char* token;
    int line_number = 1;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        line_number++;
        add_line(line);
    }

    printf("Lines added:\n");
    print_lines();

    printf("Enter a line number to delete: ");
    scanf("%d", &line_number);

    if (line_number < 1 || line_number > line_count) {
        printf("Error: invalid line number.\n");
        return 1;
    }

    free(lines[line_number - 1]);
    lines[line_number - 1] = NULL;
    line_count--;

    printf("Line %d deleted.\n", line_number);
    print_lines();

    return 0;
}