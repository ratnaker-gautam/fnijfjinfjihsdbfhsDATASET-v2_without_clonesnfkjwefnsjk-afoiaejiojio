//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_EVENTS 100

typedef struct {
    char eventName[MAX_LINE_LENGTH];
    int eventCount;
} Event;

void initializeEvents(Event events[], int *eventCount) {
    *eventCount = 0;
}

void addEvent(Event events[], int *eventCount, const char *eventName) {
    for (int i = 0; i < *eventCount; i++) {
        if (strcmp(events[i].eventName, eventName) == 0) {
            events[i].eventCount++;
            return;
        }
    }
    strncpy(events[*eventCount].eventName, eventName, MAX_LINE_LENGTH);
    events[*eventCount].eventCount = 1;
    (*eventCount)++;
}

void printSurprisingStats(const Event events[], int eventCount) {
    printf("🐸 Surprising Log Analysis Results! 🐸\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < eventCount; i++) {
        printf("Event '%s' occurred %d times! 🎉\n", events[i].eventName, events[i].eventCount);
    }
    printf("----------------------------------------------------\n");
}

void analyzeLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "🔥 Oops! Unable to open file: %s\n", filename);
        return;
    }

    Event events[MAX_EVENTS];
    int eventCount = 0;
    char line[MAX_LINE_LENGTH];

    printf("🧐 Analyzing log file: %s\n", filename);
    while (fgets(line, sizeof(line), file)) {
        // Simulating log line processing
        char *event = strtok(line, " ");
        if (event) {
            addEvent(events, &eventCount, event);
        }
    }

    fclose(file);
    printSurprisingStats(events, eventCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyzeLogFile(argv[1]);

    return EXIT_SUCCESS;
}