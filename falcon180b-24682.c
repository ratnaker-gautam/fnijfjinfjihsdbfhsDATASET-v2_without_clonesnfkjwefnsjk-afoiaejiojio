//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    time_t timestamp;
    char message[MAX_EVENT_LENGTH];
} Event;

int numEvents = 0;
Event events[MAX_EVENTS];

void logEvent(const char* message) {
    if (numEvents >= MAX_EVENTS) {
        printf("Event buffer full!\n");
        return;
    }

    time_t now = time(NULL);
    strcpy(events[numEvents].message, message);
    events[numEvents].timestamp = now;
    numEvents++;
}

void printEvent(int index) {
    if (index >= numEvents) {
        printf("Invalid event index.\n");
        return;
    }

    printf("%s - %s\n", ctime(&events[index].timestamp), events[index].message);
}

int main() {
    logEvent("Program started.");

    for (int i = 0; i < 10; i++) {
        char buffer[MAX_EVENT_LENGTH];
        sprintf(buffer, "Event %d", i + 1);
        logEvent(buffer);
        sleep(1);
    }

    logEvent("Program ended.");

    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Print all events\n");
        printf("2. Print a specific event (enter index)\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            for (int i = 0; i < numEvents; i++) {
                printEvent(i);
            }
            break;
        case 2:
            int index;
            scanf("%d", &index);
            printEvent(index);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}