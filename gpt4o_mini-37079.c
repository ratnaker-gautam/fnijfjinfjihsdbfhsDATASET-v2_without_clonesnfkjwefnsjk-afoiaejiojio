//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_LEVELS 3

typedef enum {
    INFO,
    WARNING,
    ERROR,
    UNKNOWN
} LogLevel;

const char *logLevelNames[LOG_LEVELS] = {
    "INFO",
    "WARNING",
    "ERROR"
};

LogLevel detectLogLevel(const char *line) {
    if (strstr(line, "INFO")) {
        return INFO;
    } else if (strstr(line, "WARNING")) {
        return WARNING;
    } else if (strstr(line, "ERROR")) {
        return ERROR;
    } else {
        return UNKNOWN;
    }
}

void analyzeLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int logCounts[LOG_LEVELS] = {0};

    while (fgets(line, sizeof(line), file)) {
        LogLevel level = detectLogLevel(line);
        if (level != UNKNOWN) {
            logCounts[level]++;
        }
    }

    fclose(file);

    printf("Log Analysis Results:\n");
    for (int i = 0; i < LOG_LEVELS; i++) {
        printf("%s: %d\n", logLevelNames[i], logCounts[i]);
    }
}

void displayUsage() {
    printf("Usage: ./log_analyzer <log_file>\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage();
        return EXIT_FAILURE;
    }

    analyzeLogFile(argv[1]);
    return EXIT_SUCCESS;
}