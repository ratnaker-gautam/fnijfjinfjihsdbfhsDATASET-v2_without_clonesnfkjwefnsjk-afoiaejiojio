//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVELS 5
#define MAX_LOG_LEVEL_LEN 10

typedef struct {
    char level[MAX_LOG_LEVEL_LEN];
    int count;
} LogLevelCount;

void initializeLogLevels(LogLevelCount logLevels[]) {
    strcpy(logLevels[0].level, "INFO");
    logLevels[0].count = 0;
    
    strcpy(logLevels[1].level, "ERROR");
    logLevels[1].count = 0;
    
    strcpy(logLevels[2].level, "DEBUG");
    logLevels[2].count = 0;
    
    strcpy(logLevels[3].level, "WARNING");
    logLevels[3].count = 0;
    
    strcpy(logLevels[4].level, "CRITICAL");
    logLevels[4].count = 0;
}

void printLogSummary(LogLevelCount logLevels[], int size) {
    printf("\n--- Log Summary ---\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", logLevels[i].level, logLevels[i].count);
    }
    printf("--------------------\n");
}

int getLogLevelIndex(char *level) {
    if (strcmp(level, "INFO") == 0) return 0;
    else if (strcmp(level, "ERROR") == 0) return 1;
    else if (strcmp(level, "DEBUG") == 0) return 2;
    else if (strcmp(level, "WARNING") == 0) return 3;
    else if (strcmp(level, "CRITICAL") == 0) return 4;
    return -1; // for unknown log levels
}

void analyzeLogs(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    LogLevelCount logLevels[MAX_LOG_LEVELS];
    initializeLogLevels(logLevels);

    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        char *level = strtok(line, " "); // assume log level is the first word
        int index = getLogLevelIndex(level);
        
        if (index != -1) {
            logLevels[index].count++;
        }
    }

    fclose(file);

    // Print summary
    printLogSummary(logLevels, MAX_LOG_LEVELS);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyzeLogs(argv[1]);
    return EXIT_SUCCESS;
}