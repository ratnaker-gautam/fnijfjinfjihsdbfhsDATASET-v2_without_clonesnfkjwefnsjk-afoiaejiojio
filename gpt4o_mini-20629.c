//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINE 256
#define MAX_LOG_LEVEL 10

typedef struct {
    char level[MAX_LOG_LEVEL];
    int count;
} LogLevelCount;

void initializeLogCount(LogLevelCount *logCountArray, int size) {
    const char *levels[] = {"INFO", "WARNING", "ERROR"};
    for (int i = 0; i < size; i++) {
        strcpy(logCountArray[i].level, levels[i]);
        logCountArray[i].count = 0;
    }
}

void analyzeLogFile(const char *filename, LogLevelCount *logCountArray, int size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }

    char line[MAX_LOG_LINE];
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < size; i++) {
            if (strstr(line, logCountArray[i].level) != NULL) {
                logCountArray[i].count++;
                break; // Only count the first matching log level
            }
        }
    }

    fclose(file);
}

void printLogCounts(LogLevelCount *logCountArray, int size) {
    printf("Log Level Summary:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", logCountArray[i].level, logCountArray[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    LogLevelCount logCountArray[3];
    initializeLogCount(logCountArray, 3);
    analyzeLogFile(argv[1], logCountArray, 3);
    printLogCounts(logCountArray, 3);

    return 0;
}