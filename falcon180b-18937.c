//Falcon-180B DATASET v1.0 Category: System event logger ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 100
#define MAX_LOG_ENTRIES 50

typedef struct {
    char event[50];
    char details[200];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_SIZE];
int logIndex = 0;

void addLogEntry(char* event, char* details) {
    if (logIndex >= MAX_LOG_SIZE) {
        printf("Log is full. Cannot add more entries.\n");
        return;
    }

    strcpy(log[logIndex].event, event);
    strcpy(log[logIndex].details, details);
    log[logIndex].timestamp = time(NULL);

    logIndex++;
}

void displayLog() {
    if (logIndex == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < logIndex; i++) {
        printf("%s - %s\n", log[i].event, log[i].details);
    }
}

int main() {
    addLogEntry("Program started", "The journey begins...");

    int choice;
    while (1) {
        printf("1. Add log entry\n2. Display log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[50];
                char details[200];
                printf("Enter event: ");
                scanf("%s", event);
                printf("Enter details: ");
                scanf("%s", details);
                addLogEntry(event, details);
                break;
            case 2:
                displayLog();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}