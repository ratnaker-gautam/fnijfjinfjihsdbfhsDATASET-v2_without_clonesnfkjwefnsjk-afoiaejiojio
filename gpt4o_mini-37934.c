//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_IP_LENGTH 16
#define MAX_ENTRIES 1000

typedef struct {
    char ip[MAX_IP_LENGTH];
    int count;
} LogEntry;

void processLogFile(const char *filename, LogEntry entries[], int *numEntries);
void printSummary(LogEntry entries[], int numEntries);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogEntry entries[MAX_ENTRIES] = {0};
    int numEntries = 0;
    
    processLogFile(argv[1], entries, &numEntries);
    printSummary(entries, numEntries);

    return EXIT_SUCCESS;
}

void processLogFile(const char *filename, LogEntry entries[], int *numEntries) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        char *ip = strtok(line, " ");
        if (ip != NULL) {
            int found = 0;
            for (int i = 0; i < *numEntries; i++) {
                if (strcmp(entries[i].ip, ip) == 0) {
                    entries[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found && *numEntries < MAX_ENTRIES) {
                strcpy(entries[*numEntries].ip, ip);
                entries[*numEntries].count = 1;
                (*numEntries)++;
            }
        }
    }
    fclose(file);
}

void printSummary(LogEntry entries[], int numEntries) {
    printf("IP Address Summary:\n");
    printf("-------------------\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s: %d\n", entries[i].ip, entries[i].count);
    }
}