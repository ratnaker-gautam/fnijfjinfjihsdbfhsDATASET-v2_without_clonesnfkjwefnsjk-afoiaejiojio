//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVEL_LENGTH 10

typedef struct {
    char level[MAX_LOG_LEVEL_LENGTH];
    int count;
} LogLevelCount;

void initializeLogLevelCounts(LogLevelCount *logCount, int *levelCount) {
    strcpy(logCount[0].level, "INFO");
    strcpy(logCount[1].level, "WARNING");
    strcpy(logCount[2].level, "ERROR");
    for(int i = 0; i < 3; i++) {
        logCount[i].count = 0;
    }
    *levelCount = 3;
}

void processLogLine(char *line, LogLevelCount *logCount, int levelCount) {
    for(int i = 0; i < levelCount; i++) {
        if (strstr(line, logCount[i].level) != NULL) {
            logCount[i].count++;
        }
    }
}

void printLogSummary(LogLevelCount *logCount, int levelCount) {
    printf("Log Summary:\n");
    for(int i = 0; i < levelCount; i++) {
        printf("%s: %d\n", logCount[i].level, logCount[i].count);
    }
}

void readLogFile(const char *filePath) {
    FILE *file = fopen(filePath, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    LogLevelCount logCount[3];
    int levelCount;

    initializeLogLevelCounts(logCount, &levelCount);
    
    while (fgets(line, sizeof(line), file)) {
        processLogLine(line, logCount, levelCount);
    }

    fclose(file);

    printLogSummary(logCount, levelCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    readLogFile(argv[1]);
    
    return 0;
}