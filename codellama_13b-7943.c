//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: accurate
// C Log Analysis Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LENGTH 100
#define MAX_LOG_ENTRIES 100

typedef struct {
    char message[MAX_LOG_LENGTH];
    int level;
} LogEntry;

int main() {
    LogEntry log[MAX_LOG_ENTRIES];
    int i, j, k;
    char line[MAX_LOG_LENGTH];
    int level;

    // Initialize the log entries
    for (i = 0; i < MAX_LOG_ENTRIES; i++) {
        log[i].level = -1;
        log[i].message[0] = '\0';
    }

    // Read the log file
    FILE *fp = fopen("log.txt", "r");
    if (fp == NULL) {
        printf("Error: unable to open log file\n");
        return 1;
    }

    i = 0;
    while (fgets(line, MAX_LOG_LENGTH, fp) != NULL) {
        if (line[0] == '[') {
            level = atoi(line + 1);
            j = 0;
            while (line[j] != ']') {
                log[i].message[j] = line[j];
                j++;
            }
            log[i].message[j] = '\0';
            log[i].level = level;
            i++;
        }
    }

    // Sort the log entries by level
    for (i = 0; i < MAX_LOG_ENTRIES - 1; i++) {
        for (j = i + 1; j < MAX_LOG_ENTRIES; j++) {
            if (log[i].level < log[j].level) {
                k = log[i].level;
                log[i].level = log[j].level;
                log[j].level = k;

                strcpy(line, log[i].message);
                strcpy(log[i].message, log[j].message);
                strcpy(log[j].message, line);
            }
        }
    }

    // Print the sorted log entries
    for (i = 0; i < MAX_LOG_ENTRIES; i++) {
        if (log[i].level != -1) {
            printf("%d: %s\n", log[i].level, log[i].message);
        }
    }

    fclose(fp);
    return 0;
}