//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVEL_LENGTH 10

typedef struct {
    char level[MAX_LOG_LEVEL_LENGTH];
    int count;
} LogLevelCount;

void initializeLogLevelCounts(LogLevelCount *logCounts, int size) {
    for (int i = 0; i < size; i++) {
        strcpy(logCounts[i].level, "");
        logCounts[i].count = 0;
    }
}

void countLogLevels(const char *filename, LogLevelCount *logCounts, int size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < size; i++) {
            if (strstr(line, logCounts[i].level) != NULL) {
                logCounts[i].count++;
            }
        }
    }

    fclose(file);
}

void printLogCounts(LogLevelCount *logCounts, int size) {
    printf("Log Level Summary:\n");
    printf("--------------------\n");
    for (int i = 0; i < size; i++) {
        if (logCounts[i].count > 0) {
            printf("%s: %d\n", logCounts[i].level, logCounts[i].count);
        }
    }
}

void readLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    printf("Contents of log file:\n");
    printf("----------------------\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *logFilename = argv[1];

    LogLevelCount logCounts[3];
    strcpy(logCounts[0].level, "INFO");
    strcpy(logCounts[1].level, "WARNING");
    strcpy(logCounts[2].level, "ERROR");

    initializeLogLevelCounts(logCounts, 3);
    readLogFile(logFilename);
    countLogLevels(logFilename, logCounts, 3);
    printLogCounts(logCounts, 3);

    return EXIT_SUCCESS;
}