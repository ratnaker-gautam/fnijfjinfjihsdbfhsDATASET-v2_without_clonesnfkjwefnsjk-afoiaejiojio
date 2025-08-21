//Falcon-180B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100

typedef struct {
    char type[20];
    char description[80];
    time_t timestamp;
} Event;

void add_event(Event* events, int count, char* type, char* description) {
    if (count >= MAX_EVENTS) {
        printf("Event log is full. Cannot add more events.\n");
        return;
    }

    strcpy(events[count].type, type);
    strcpy(events[count].description, description);
    events[count].timestamp = time(NULL);
    count++;
}

void display_events(Event* events, int count) {
    printf("\nEvent Log:\n");
    printf("-------------------------\n");
    printf("Type\tDescription\tTimestamp\n");
    printf("-------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-20s", events[i].type);
        printf("%-80s", events[i].description);
        printf("%-30s", ctime(&events[i].timestamp));
        printf("\n");
    }
}

int main() {
    Event events[MAX_EVENTS];
    int count = 0;

    add_event(events, count, "System Start", "Medieval Kingdom Event Logger initialized");

    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Add event\n2. Display events\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char type[21];
                char description[81];
                printf("Enter event type: ");
                scanf("%s", type);
                printf("Enter event description: ");
                scanf("%[^\n]", description);
                add_event(events, count, type, description);
                break;
            case 2:
                display_events(events, count);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}