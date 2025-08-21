//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_DESC_LENGTH 256

typedef struct {
    time_t timestamp;
    char description[MAX_DESC_LENGTH];
    int eventType;
} SystemEvent;

typedef struct {
    SystemEvent events[MAX_EVENTS];
    int eventCount;
} EventLogger;

void initializeLogger(EventLogger *logger) {
    logger->eventCount = 0;
}

void logEvent(EventLogger *logger, const char *description, int eventType) {
    if (logger->eventCount < MAX_EVENTS) {
        logger->events[logger->eventCount].timestamp = time(NULL);
        strncpy(logger->events[logger->eventCount].description, description, MAX_DESC_LENGTH);
        logger->events[logger->eventCount].eventType = eventType;
        logger->eventCount++;
    } else {
        printf("Event log full, cannot log more events.\n");
    }
}

void displayEvents(EventLogger *logger) {
    for (int i = 0; i < logger->eventCount; i++) {
        char buffer[20];
        struct tm *tm_info = localtime(&logger->events[i].timestamp);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] - Type %d: %s\n", buffer, logger->events[i].eventType, logger->events[i].description);
    }
}

void saveEventsToFile(EventLogger *logger, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        for (int i = 0; i < logger->eventCount; i++) {
            fprintf(file, "%ld,%d,%s\n", logger->events[i].timestamp, logger->events[i].eventType, logger->events[i].description);
        }
        fclose(file);
        printf("Events saved to '%s'.\n", filename);
    } else {
        perror("Could not open file for writing");
    }
}

void simulatingApocalypticEvents(EventLogger *logger) {
    logEvent(logger, "The sun disappeared behind a thick layer of clouds.", 1);
    logEvent(logger, "Radio signal received: distress call at coordinates X: 404 Y: 104.", 2);
    logEvent(logger, "Found a cache of resources. Remaining supplies: food = 5, water = 3.", 0);
    logEvent(logger, "Breach detected! Walls have been compromised.", 3);
    logEvent(logger, "Friendly survivor spotted. Attempting contact.", 2);
    logEvent(logger, "Radio static intensifies. Possible marauder presence nearby.", 3);
    logEvent(logger, "Set up camp in the remains of a whitewashed building.", 0);
    logEvent(logger, "Distressing screams. We're not alone out here.", 3);
    logEvent(logger, "Rescued an injured survivor. Supplies traded for medical aid.", 2);
    logEvent(logger, "Night falls over the desolate landscape. Fires lit for safety.", 0);
}

int selectEventType() {
    int type;
    printf("Select Event Type (0: Information, 1: Warning, 2: Distress, 3: Alert): ");
    scanf("%d", &type);
    return type >= 0 && type <= 3 ? type : 0;
}

void recordCustomEvent(EventLogger *logger) {
    char description[MAX_DESC_LENGTH];
    int type = selectEventType();
    printf("Enter an event description (max %d characters): ", MAX_DESC_LENGTH - 1);
    scanf(" %[^\n]s", description);
    logEvent(logger, description, type);
}

int main() {
    EventLogger logger;
    initializeLogger(&logger);

    simulatingApocalypticEvents(&logger);
    recordCustomEvent(&logger);

    printf("\nEvent Log:\n");
    displayEvents(&logger);

    saveEventsToFile(&logger, "event_log.txt");

    return 0;
}