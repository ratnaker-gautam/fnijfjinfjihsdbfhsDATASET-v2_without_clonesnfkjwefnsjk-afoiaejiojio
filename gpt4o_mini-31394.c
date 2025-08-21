//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_URL_LENGTH 256
#define MAX_IP_LENGTH 16

typedef struct {
    char ip[MAX_IP_LENGTH];
    char url[MAX_URL_LENGTH];
} LogEntry;

typedef struct {
    char url[MAX_URL_LENGTH];
    int count;
} UrlCount;

// Function Prototypes
void parseLogFile(const char *filename, LogEntry logs[], int *logCount);
void analyzeLogs(LogEntry logs[], int logCount);
void printMostAccessedPages(UrlCount urlCounts[], int uniqueUrlCount);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogEntry logs[MAX_LOG_ENTRIES];
    int logCount = 0;

    parseLogFile(argv[1], logs, &logCount);
    analyzeLogs(logs, logCount);

    return EXIT_SUCCESS;
}

void parseLogFile(const char *filename, LogEntry logs[], int *logCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[512];
    while (fgets(line, sizeof(line), file) && *logCount < MAX_LOG_ENTRIES) {
        char ip[MAX_IP_LENGTH];
        char method[8], path[MAX_URL_LENGTH], protocol[10];
        int statusCode, size;

        sscanf(line, "%s - - [%*[^]]] \"%s %s %s\" %d %d", ip, method, path, protocol, &statusCode, &size);
        
        strcpy(logs[*logCount].ip, ip);
        strcpy(logs[*logCount].url, path);
        (*logCount)++;
    }

    fclose(file);
}

void analyzeLogs(LogEntry logs[], int logCount) {
    UrlCount urlCounts[MAX_LOG_ENTRIES];
    int uniqueUrlCount = 0;
    
    for (int i = 0; i < logCount; i++) {
        int found = 0;
        
        for (int j = 0; j < uniqueUrlCount; j++) {
            if (strcmp(urlCounts[j].url, logs[i].url) == 0) {
                urlCounts[j].count++;
                found = 1;
                break;
            }
        }
        
        if (!found) {
            strcpy(urlCounts[uniqueUrlCount].url, logs[i].url);
            urlCounts[uniqueUrlCount].count = 1;
            uniqueUrlCount++;
        }
    }

    printf("Total Requests: %d\n", logCount);
    printf("Unique Visitors: %d\n", uniqueUrlCount);
    printMostAccessedPages(urlCounts, uniqueUrlCount);
}

void printMostAccessedPages(UrlCount urlCounts[], int uniqueUrlCount) {
    printf("\nMost Accessed Pages:\n");
    
    // Simple Bubble Sort to sort most accessed URLs
    for (int i = 0; i < uniqueUrlCount - 1; i++) {
        for (int j = 0; j < uniqueUrlCount - i - 1; j++) {
            if (urlCounts[j].count < urlCounts[j + 1].count) {
                UrlCount temp = urlCounts[j];
                urlCounts[j] = urlCounts[j + 1];
                urlCounts[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < uniqueUrlCount; i++) {
        printf("%s - %d requests\n", urlCounts[i].url, urlCounts[i].count);
    }
}