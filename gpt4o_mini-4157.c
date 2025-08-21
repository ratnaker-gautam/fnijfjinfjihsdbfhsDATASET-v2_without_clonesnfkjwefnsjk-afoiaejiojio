//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LEVEL 10
#define MAX_LINE_LENGTH 256

typedef struct {
    char level[MAX_LOG_LEVEL];
    int count;
} LogLevelCount;

void initializeLogLevelCounts(LogLevelCount counts[]) {
    const char *levels[] = {"INFO", "WARN", "ERROR", "DEBUG", "FATAL"};
    for (int i = 0; i < 5; i++) {
        strcpy(counts[i].level, levels[i]);
        counts[i].count = 0;
    }
}

void printSummary(LogLevelCount counts[], int size) {
    printf("🐾 Log Summary: 🐾\n");
    for (int i = 0; i < size; i++) {
        printf("🔹 %s: %d occurrences\n", counts[i].level, counts[i].count);
    }
}

void readLogFile(const char *filename, LogLevelCount counts[]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "🚨 Cannot open log file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        for (int i = 0; i < 5; i++) {
            if (strstr(line, counts[i].level) != NULL) {
                counts[i].count++;
            }
        }
    }

    fclose(file);
}

void surpriseMe(LogLevelCount counts[]) {
    printf("🎉 Surprise Elements in the logs! 🎉\n");
    for (int i = 0; i < 5; i++) {
        if (counts[i].count > 0) {
            printf("✨ There are actually %d brave souls reporting %s!\n", counts[i].count, counts[i].level);
        }
    }

    int totalLogs = 0;
    for (int i = 0; i < 5; i++) {
        totalLogs += counts[i].count;
    }

    if (totalLogs == 0) {
        printf("😱 No logs to report, the quiet is unnerving!\n");
    } else {
        printf("🎭 Total logs received: %d. Now, let's get down to business!\n", totalLogs);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "🛑 Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogLevelCount counts[5];
    initializeLogLevelCounts(counts);
    readLogFile(argv[1], counts);
    printSummary(counts, 5);
    surpriseMe(counts);

    return EXIT_SUCCESS;
}