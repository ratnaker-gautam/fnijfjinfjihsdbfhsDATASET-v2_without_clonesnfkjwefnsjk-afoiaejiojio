//Falcon-180B DATASET v1.0 Category: System event logger ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

typedef struct {
    char type[EVENT_SIZE];
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

FILE *logFile;
int eventCount = 0;

void initLogger() {
    logFile = fopen("event.log", "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
}

void logEvent(char *type, char *message) {
    if (eventCount >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    Event event;
    strncpy(event.type, type, EVENT_SIZE);
    strncpy(event.message, message, EVENT_SIZE);
    event.timestamp = time(NULL);

    fprintf(logFile, "%s - %s\n", ctime(&event.timestamp), event.message);
    fflush(logFile);

    eventCount++;
}

void closeLogger() {
    fclose(logFile);
}

int main() {
    initLogger();

    logEvent("INFO", "Program started.");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an INFO event\n");
        printf("2. Log a WARNING event\n");
        printf("3. Log an ERROR event\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                logEvent("INFO", "INFO event logged.");
                break;
            case 2:
                logEvent("WARNING", "WARNING event logged.");
                break;
            case 3:
                logEvent("ERROR", "ERROR event logged.");
                break;
            case 4:
                closeLogger();
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}