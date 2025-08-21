//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000

typedef struct {
    char *line;
    int line_number;
} Line;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 2;
    }

    int num_lines = 0;
    Line lines[MAX_NUM_LINES];
    char buffer[MAX_LINE_LENGTH];

    while (fgets(buffer, MAX_LINE_LENGTH, log_file)!= NULL) {
        if (num_lines >= MAX_NUM_LINES) {
            printf("Error: Reached maximum number of lines.\n");
            fclose(log_file);
            return 3;
        }

        Line new_line = {.line = strdup(buffer),.line_number = num_lines + 1};
        lines[num_lines++] = new_line;
    }

    fclose(log_file);

    printf("Log file contents:\n");
    for (int i = 0; i < num_lines; i++) {
        printf("%d: %s\n", lines[i].line_number, lines[i].line);
    }

    for (int i = 0; i < num_lines; i++) {
        free(lines[i].line);
    }

    return 0;
}