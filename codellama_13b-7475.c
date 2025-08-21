//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: single-threaded
// Log analysis program in single-threaded style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1000
#define MAX_NUM_LOGS 100

typedef struct {
    char message[MAX_LINE_LEN];
    int level;
} LogEntry;

void log_analysis(FILE *log_file) {
    LogEntry logs[MAX_NUM_LOGS];
    int num_logs = 0;

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, log_file) != NULL) {
        if (strlen(line) > 0) {
            char *level_str = strtok(line, " ");
            char *message = strtok(NULL, " ");
            if (level_str != NULL && message != NULL) {
                int level = atoi(level_str);
                strcpy(logs[num_logs].message, message);
                logs[num_logs].level = level;
                num_logs++;
            }
        }
    }

    for (int i = 0; i < num_logs; i++) {
        printf("%s (level: %d)\n", logs[i].message, logs[i].level);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file %s\n", argv[1]);
        return 1;
    }

    log_analysis(log_file);

    fclose(log_file);
    return 0;
}