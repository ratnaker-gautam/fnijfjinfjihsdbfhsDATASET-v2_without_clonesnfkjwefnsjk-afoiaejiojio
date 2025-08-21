//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINES 1000
#define MAX_LOG_LINE_LEN 1000

struct log_line {
    char line[MAX_LOG_LINE_LEN];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *fp;
    struct log_line log_lines[MAX_LOG_LINES];
    int num_lines = 0;
    int i;

    // Open the log file
    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    // Read the log lines into the array
    while (fgets(log_lines[num_lines].line, MAX_LOG_LINE_LEN, fp)!= NULL) {
        num_lines++;
        if (num_lines == MAX_LOG_LINES) {
            printf("Error: Reached maximum number of log lines.\n");
            fclose(fp);
            return 1;
        }
    }

    // Count the occurrences of each line
    for (i = 0; i < num_lines; i++) {
        log_lines[i].count = 1;
    }
    for (i = 0; i < num_lines - 1; i++) {
        int j;
        for (j = i + 1; j < num_lines; j++) {
            if (strcmp(log_lines[i].line, log_lines[j].line) == 0) {
                log_lines[i].count++;
                log_lines[j].count = 0;
            }
        }
    }

    // Print the results
    printf("Log line\tCount\n");
    for (i = 0; i < num_lines; i++) {
        if (log_lines[i].count > 0) {
            printf("%s\t%d\n", log_lines[i].line, log_lines[i].count);
        }
    }

    // Close the log file
    fclose(fp);

    return 0;
}