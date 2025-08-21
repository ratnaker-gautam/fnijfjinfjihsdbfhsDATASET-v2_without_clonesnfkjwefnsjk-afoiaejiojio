//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_EVENT_TYPES 10

typedef struct {
    char eventType[20];
    int count;
} EventCount;

void initializeEventCounts(EventCount *events, int size) {
    for (int i = 0; i < size; i++) {
        strcpy(events[i].eventType, ""); // Initialize event type
        events[i].count = 0; // Initialize count
    }
}

int findEventTypeIndex(EventCount *events, const char *eventType, int currentSize) {
    for (int i = 0; i < currentSize; i++) {
        if (strcmp(events[i].eventType, eventType) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void processLogFile(const char *filename, EventCount *events, int *currentSize) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char eventType[20];
        sscanf(line, "[%*[^]]] %s", eventType);
        
        int index = findEventTypeIndex(events, eventType, *currentSize);
        if (index == -1) {
            // Add new event type
            strcpy(events[*currentSize].eventType, eventType);
            events[*currentSize].count = 1;
            (*currentSize)++;
        } else {
            // Increment existing event type count
            events[index].count++;
        }
    }

    fclose(file);
}

void writeSummaryToFile(const char *filename, EventCount *events, int size) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open summary file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Event Type Summary:\n");
    for (int i = 0; i < size; i++) {
        if (strlen(events[i].eventType) > 0) {
            fprintf(file, "%s: %d\n", events[i].eventType, events[i].count);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <log_file> <summary_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    EventCount events[MAX_EVENT_TYPES];
    int currentSize = 0;
    
    initializeEventCounts(events, MAX_EVENT_TYPES);
    
    processLogFile(argv[1], events, &currentSize);
    writeSummaryToFile(argv[2], events, currentSize);
    
    printf("Log processing complete. Summary written to %s\n", argv[2]);

    return EXIT_SUCCESS;
}