//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVELS 3

typedef struct {
    char level[10];
    int count;
} LogLevelCount;

void initializeLogLevelCounts(LogLevelCount logLevels[]) {
    strcpy(logLevels[0].level, "INFO");
    logLevels[0].count = 0;
    
    strcpy(logLevels[1].level, "WARN");
    logLevels[1].count = 0;
    
    strcpy(logLevels[2].level, "ERROR");
    logLevels[2].count = 0;
}

void parseLogLine(const char* line, LogLevelCount logLevels[]) {
    for (int i = 0; i < MAX_LOG_LEVELS; i++) {
        if (strstr(line, logLevels[i].level) != NULL) {
            logLevels[i].count++;
            break;
        }
    }
}

void generateReport(const LogLevelCount logLevels[]) {
    printf("Log Analysis Report:\n");
    printf("=====================\n");
    for (int i = 0; i < MAX_LOG_LEVELS; i++) {
        printf("%s: %d\n", logLevels[i].level, logLevels[i].count);
    }
    printf("=====================\n");
}

void readLogFile(const char* fileName) {
    FILE* file = fopen(fileName, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    LogLevelCount logLevels[MAX_LOG_LEVELS];
    initializeLogLevelCounts(logLevels);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parseLogLine(line, logLevels);
    }

    fclose(file);
    generateReport(logLevels);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readLogFile(argv[1]);
    return EXIT_SUCCESS;
}