//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_LEVELS 3

typedef struct {
    char *level;
    int count;
} LogLevelCount;

LogLevelCount logLevels[MAX_LOG_LEVELS] = {
    {"INFO", 0},
    {"WARN", 0},
    {"ERROR", 0},
};

void analyzeLogLine(const char *line) {
    for (int i = 0; i < MAX_LOG_LEVELS; i++) {
        if (strstr(line, logLevels[i].level) != NULL) {
            logLevels[i].count++;
            break;
        }
    }
}

void printSummary() {
    printf("Log Level Summary:\n");
    for (int i = 0; i < MAX_LOG_LEVELS; i++) {
        printf("%s: %d\n", logLevels[i].level, logLevels[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        analyzeLogLine(line);
    }

    fclose(file);
    printSummary();

    return EXIT_SUCCESS;
}