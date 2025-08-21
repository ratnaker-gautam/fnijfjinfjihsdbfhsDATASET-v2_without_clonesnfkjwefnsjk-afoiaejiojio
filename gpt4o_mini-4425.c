//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    int count;
} LogEvent;

void parseLog(FILE *file, LogEvent events[], int *eventCount) {
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        char *timestamp = strtok(line, " ");
        char *event = strtok(NULL, "\n");
        
        if (event != NULL) {
            int found = 0;
            for (int i = 0; i < *eventCount; i++) {
                if (strcmp(events[i].key, event) == 0) {
                    events[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(events[*eventCount].key, event);
                events[*eventCount].count = 1;
                (*eventCount)++;
            }
        }
    }
}

void printLogAnalysis(LogEvent events[], int eventCount) {
    printf("Log Analysis Results:\n");
    printf("----------------------\n");
    for (int i = 0; i < eventCount; i++) {
        printf("Event: %-25s Count: %d\n", events[i].key, events[i].count);
    }
    printf("----------------------\n");
    
    if (eventCount > 0) {
        int maxCount = events[0].count;
        char *mostFrequentEvent = events[0].key;
        
        for (int i = 1; i < eventCount; i++) {
            if (events[i].count > maxCount) {
                maxCount = events[i].count;
                mostFrequentEvent = events[i].key;
            }
        }
        
        printf("Most Frequent Event: %s occurred %d times\n", mostFrequentEvent, maxCount);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    LogEvent events[MAX_LINES];
    int eventCount = 0;

    parseLog(file, events, &eventCount);
    fclose(file);
    
    printLogAnalysis(events, eventCount);

    return EXIT_SUCCESS;
}