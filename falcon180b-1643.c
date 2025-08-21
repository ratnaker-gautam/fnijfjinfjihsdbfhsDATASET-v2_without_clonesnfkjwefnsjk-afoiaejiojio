//Falcon-180B DATASET v1.0 Category: System event logger ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 64

typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

FILE *eventLog;

void initEventLog() {
    eventLog = fopen("event_log.txt", "w");
    if (eventLog == NULL) {
        printf("Error: Failed to open event log file.\n");
        exit(1);
    }
}

void logEvent(const char *message) {
    time_t now = time(NULL);
    strftime(message + strlen(message), EVENT_SIZE - strlen(message), " [%Y-%m-%d %H:%M:%S]", localtime(&now));
    fprintf(eventLog, "%s\n", message);
    fflush(eventLog);
}

void closeEventLog() {
    fclose(eventLog);
}

int main() {
    initEventLog();

    logEvent("Starting the program...");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. View event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char eventMessage[EVENT_SIZE];
                printf("Enter your message: ");
                scanf("%s", eventMessage);
                logEvent(eventMessage);
                break;
            case 2:
                rewind(eventLog);
                while (fgets(eventMessage, EVENT_SIZE, eventLog)!= NULL) {
                    printf("%s", eventMessage);
                }
                break;
            case 3:
                closeEventLog();
                printf("Exiting gracefully...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}