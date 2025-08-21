//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVELS 3

typedef struct {
    int info;
    int warning;
    int error;
} LogLevels;

void processLogLine(const char *line, LogLevels *levels);
void analyzeLogFile(FILE *file, LogLevels *levels);
void printLogAnalysis(LogLevels levels, const char *filename);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    LogLevels levels = {0, 0, 0};
    analyzeLogFile(logFile, &levels);
    fclose(logFile);

    printLogAnalysis(levels, argv[1]);
    return EXIT_SUCCESS;
}

void processLogLine(const char *line, LogLevels *levels) {
    if (strstr(line, "INFO")) {
        levels->info++;
    } else if (strstr(line, "WARNING")) {
        levels->warning++;
    } else if (strstr(line, "ERROR")) {
        levels->error++;
    }
}

void analyzeLogFile(FILE *file, LogLevels *levels) {
    char line[MAX_LINE_LENGTH];

    if (fgets(line, sizeof(line), file) != NULL) {
        processLogLine(line, levels);
        analyzeLogFile(file, levels);  // Recursive call
    }
}

void printLogAnalysis(LogLevels levels, const char *filename) {
    printf("Log Analysis for file: %s\n", filename);
    printf("INFO: %d\n", levels.info);
    printf("WARNING: %d\n", levels.warning);
    printf("ERROR: %d\n", levels.error);
}