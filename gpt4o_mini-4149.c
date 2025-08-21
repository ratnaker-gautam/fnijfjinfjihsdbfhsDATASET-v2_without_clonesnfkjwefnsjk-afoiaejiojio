//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 2048
#define MAX_ENTRIES 100
#define KEYWORD_SIZE 20

typedef struct {
    char entry[MAX_LOG_SIZE];
    int occurrences;
} LogEntry;

void analyze_logs(LogEntry logEntries[], int *entryCount, FILE *logFile) {
    char *keywords[] = {"attack", "disease", "famine", "betrayal", "collapse"};
    int keywordCount = sizeof(keywords) / sizeof(keywords[0]);

    char buffer[MAX_LOG_SIZE];
    while(fgets(buffer, sizeof(buffer), logFile)) {
        for(int i = 0; i < keywordCount; i++) {
            if(strstr(buffer, keywords[i])) {
                strcpy(logEntries[*entryCount].entry, keywords[i]);
                logEntries[*entryCount].occurrences += 1;
                (*entryCount)++;
            }
        }
    }
}

void print_summary(LogEntry logEntries[], int entryCount) {
    printf("Post-Apocalyptic Log Analysis Summary:\n");
    printf("========================================\n");
    for(int i = 0; i < entryCount; i++) {
        printf("Keyword: %s, Occurrences: %d\n", logEntries[i].entry, logEntries[i].occurrences);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *logFile = fopen(argv[1], "r");
    if (!logFile) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    LogEntry logEntries[MAX_ENTRIES] = {0};
    int entryCount = 0;

    analyze_logs(logEntries, &entryCount, logFile);
    fclose(logFile);

    print_summary(logEntries, entryCount);

    return EXIT_SUCCESS;
}