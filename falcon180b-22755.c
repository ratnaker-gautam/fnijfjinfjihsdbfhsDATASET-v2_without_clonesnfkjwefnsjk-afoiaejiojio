//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char *line;
    int line_num;
} LineInfo;

LineInfo lines[MAX_NUM_LINES];
int num_lines = 0;

void add_line(char *line, int line_num) {
    if (num_lines >= MAX_NUM_LINES) {
        printf("Error: Maximum number of lines reached.\n");
        return;
    }
    lines[num_lines].line = strdup(line);
    lines[num_lines].line_num = line_num;
    num_lines++;
}

int main() {
    char line[MAX_LINE_LENGTH];
    int line_num = 1;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        add_line(line, line_num);
        line_num++;
    }

    printf("Total lines: %d\n", num_lines);

    if (num_lines == 0) {
        printf("No lines found.\n");
        return 0;
    }

    printf("Line lengths:\n");
    for (int i = 0; i < num_lines; i++) {
        printf("%d: %d\n", lines[i].line_num, strlen(lines[i].line));
    }

    printf("Longest line: %d\n", strlen(lines[0].line));
    printf("Shortest line: %d\n", strlen(lines[num_lines - 1].line));

    return 0;
}