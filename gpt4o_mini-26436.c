//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ENTRIES 1000

typedef struct {
    char ip_address[16];
    char date[30];
    char request_method[10];
    char resource[255];
    int response_code;
} LogEntry;

int parseLogLine(const char *line, LogEntry *entry) {
    char date[30], method[10], resource[255];
    int responseCode;

    // Example log line: 192.168.1.1 [10/Oct/2000:13:55:36 -0700] "GET /apache_pb.gif HTTP/1.0" 200
    int ret = sscanf(line, "%15s [%29[^]]] \"%9s %254s HTTP/1.0\" %d",
                     entry->ip_address, date, method, resource, &responseCode);
    
    if (ret != 5) {
        return 0; // Parsing failed
    }

    strcpy(entry->date, date);
    strcpy(entry->request_method, method);
    strcpy(entry->resource, resource);
    entry->response_code = responseCode;

    return 1; // Parsing succeeded
}

void analyzeLogs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    LogEntry entries[MAX_ENTRIES];
    int entryCount = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) && entryCount < MAX_ENTRIES) {
        if (parseLogLine(line, &entries[entryCount])) {
            entryCount++;
        }
    }

    fclose(file);

    // Analyze collected log entries
    printf("Log Analysis Report:\n");
    printf("====================\n");
    printf("Total Entries: %d\n", entryCount);

    // Calculate response codes
    int successCount = 0, errorCount = 0;
    for (int i = 0; i < entryCount; i++) {
        if (entries[i].response_code >= 200 && entries[i].response_code < 400) {
            successCount++;
        } else if (entries[i].response_code >= 400) {
            errorCount++;
        }
    }

    printf("Successful Requests (2xx & 3xx): %d\n", successCount);
    printf("Error Requests (4xx & 5xx): %d\n", errorCount);

    // Find most requested resources
    int resourceCount[MAX_ENTRIES] = {0};
    char resources[MAX_ENTRIES][255];

    for (int i = 0; i < entryCount; i++) {
        int found = 0;
        for (int j = 0; j < entryCount; j++) {
            // Look for duplicates
            if (strcmp(entries[i].resource, resources[j]) == 0) {
                resourceCount[j]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(resources[i], entries[i].resource);
            resourceCount[i] = 1;
        }
    }

    printf("Most Requested Resources:\n");
    for (int i = 0; i < entryCount; i++) {
        if (resourceCount[i] > 0) {
            printf("%s: %d times\n", resources[i], resourceCount[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    analyzeLogs(argv[1]);
    return 0;
}