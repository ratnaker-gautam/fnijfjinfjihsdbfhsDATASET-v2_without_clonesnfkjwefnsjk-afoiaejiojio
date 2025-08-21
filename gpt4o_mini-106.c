//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_LEVELS 5
#define MAX_LOG_FILES 5

typedef struct {
    char name[20];
    int count;
} LogLevel;

typedef struct {
    LogLevel levels[MAX_LOG_LEVELS];
    int level_count;
} LogAnalysis;

void initializeLogLevels(LogAnalysis *analysis) {
    const char *default_levels[] = {"INFO", "WARNING", "ERROR", "DEBUG", "CRITICAL"};
    analysis->level_count = sizeof(default_levels) / sizeof(default_levels[0]);
    
    for (int i = 0; i < analysis->level_count; i++) {
        strcpy(analysis->levels[i].name, default_levels[i]);
        analysis->levels[i].count = 0;
    }
}

void analyzeLogFile(const char *filename, LogAnalysis *analysis) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open log file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < analysis->level_count; i++) {
            if (strstr(line, analysis->levels[i].name)) {
                analysis->levels[i].count++;
            }
        }
    }

    fclose(file);
}

void printAnalysis(LogAnalysis *analysis) {
    printf("Log Analysis Results:\n");
    printf("----------------------\n");
    
    for (int i = 0; i < analysis->level_count; i++) {
        printf("%s: %d\n", analysis->levels[i].name, analysis->levels[i].count);
    }
}

int main(int argc, char *argv[]) {
    LogAnalysis analysis;
    initializeLogLevels(&analysis);

    if (argc < 2) {
        fprintf(stderr, "Usage: %s log_file1 [log_file2 ...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        printf("Analyzing file: %s\n", argv[i]);
        analyzeLogFile(argv[i], &analysis);
    }

    printAnalysis(&analysis);
    return EXIT_SUCCESS;
}