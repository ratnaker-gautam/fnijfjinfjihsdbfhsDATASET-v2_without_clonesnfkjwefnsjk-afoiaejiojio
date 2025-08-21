//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100000
#define MAX_LINE_LENGTH 1024

typedef struct {
    char *line;
    int count;
} LineCount;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s logfile\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening logfile\n");
        exit(1);
    }

    LineCount lines[MAX_LINES];
    int num_lines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (num_lines >= MAX_LINES) {
            printf("Maximum number of lines reached\n");
            break;
        }
        lines[num_lines].line = strdup(line);
        lines[num_lines].count = 0;
        num_lines++;
    }
    fclose(fp);

    printf("Enter the string to search for: ");
    char search_str[MAX_LINE_LENGTH];
    fgets(search_str, MAX_LINE_LENGTH, stdin);
    search_str[strcspn(search_str, "\n")] = '\0';

    for (int i = 0; i < num_lines; i++) {
        char *line_ptr = strtok(lines[i].line, " \t\r\n");
        while (line_ptr!= NULL) {
            if (strcasecmp(line_ptr, search_str) == 0) {
                lines[i].count++;
            }
            line_ptr = strtok(NULL, " \t\r\n");
        }
    }

    int total_count = 0;
    for (int i = 0; i < num_lines; i++) {
        printf("%d - %s\n", lines[i].count, lines[i].line);
        total_count += lines[i].count;
    }
    printf("Total count: %d\n", total_count);

    for (int i = 0; i < num_lines; i++) {
        free(lines[i].line);
    }
    return 0;
}