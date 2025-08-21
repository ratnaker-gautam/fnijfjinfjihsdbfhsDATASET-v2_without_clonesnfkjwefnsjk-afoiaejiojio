//Falcon-180B DATASET v1.0 Category: System event logger ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_NUM 100
#define MAX_EVENT_LEN 50

typedef struct {
    char event[MAX_EVENT_LEN];
    time_t timestamp;
} Event;

int event_num = 0;
Event events[MAX_EVENT_NUM];

void log_event(char* event_str) {
    time_t now = time(NULL);
    struct tm* time_info = localtime(&now);
    char time_str[20];
    strftime(time_str, 20, "%Y-%m-%d %H:%M:%S", time_info);

    if (event_num >= MAX_EVENT_NUM) {
        printf("Event buffer is full!\n");
        return;
    }

    strncpy(events[event_num].event, event_str, MAX_EVENT_LEN);
    events[event_num].timestamp = now;
    event_num++;
}

void print_events() {
    printf("Event log:\n");
    printf("--------------------\n");
    for (int i = 0; i < event_num; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event_str[MAX_EVENT_LEN];
                printf("Enter event description: ");
                scanf("%s", event_str);
                log_event(event_str);
                break;
            case 2:
                print_events();
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}