//Falcon-180B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 100

typedef struct {
    char event[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int logIndex = 0;

void logEvent(char* event) {
    time_t currentTime = time(NULL);
    strncpy(log[logIndex].event, event, MAX_LOG_ENTRY_LENGTH);
    log[logIndex].timestamp = currentTime;
    logIndex++;
    if (logIndex >= MAX_LOG_ENTRIES) {
        logIndex = 0;
    }
}

void printLog() {
    printf("Log:\n");
    for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
        if (log[i].timestamp!= 0) {
            printf("%s - %s\n", ctime(&log[i].timestamp), log[i].event);
        }
    }
}

int main() {
    logEvent("Program started");
    printf("Welcome to the Kingdom of C!\n");

    int choice;
    while (1) {
        printf("What would you like to do?\n");
        printf("1. Attack another kingdom\n");
        printf("2. Defend your kingdom\n");
        printf("3. Build a castle\n");
        printf("4. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                logEvent("Attacking another kingdom");
                printf("You have successfully attacked another kingdom!\n");
                break;
            case 2:
                logEvent("Defending your kingdom");
                printf("You have successfully defended your kingdom!\n");
                break;
            case 3:
                logEvent("Building a castle");
                printf("You have successfully built a castle!\n");
                break;
            case 4:
                logEvent("Exiting the program");
                printf("Farewell, brave warrior!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}