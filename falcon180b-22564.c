//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000

struct LogLine {
    char ip[16];
    char date[32];
    char method[10];
    char url[MAX_LINE_LENGTH];
    int status_code;
};

int main() {
    FILE* logfile = fopen("access.log", "r");
    if (logfile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    struct LogLine* loglines = malloc(sizeof(struct LogLine) * MAX_NUM_LINES);
    int num_lines = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, logfile)!= NULL) {
        if (num_lines >= MAX_NUM_LINES) {
            printf("Error: Log file is too large.\n");
            return 2;
        }

        struct LogLine* current_line = loglines + num_lines;
        memset(current_line, 0, sizeof(struct LogLine));

        char* token = strtok(line, " ");
        strncpy(current_line->ip, token, 15);
        token = strtok(NULL, " ");
        strncpy(current_line->date, token, 31);
        token = strtok(NULL, " ");
        strncpy(current_line->method, token, 9);
        token = strtok(NULL, " ");
        strncpy(current_line->url, token, MAX_LINE_LENGTH - 1);
        current_line->status_code = atoi(strtok(NULL, " "));

        num_lines++;
    }

    fclose(logfile);

    // Example analysis: count number of 404 errors
    int num_404s = 0;
    for (int i = 0; i < num_lines; i++) {
        if (loglines[i].status_code == 404) {
            num_404s++;
        }
    }

    printf("Number of 404 errors: %d\n", num_404s);

    free(loglines);
    return 0;
}