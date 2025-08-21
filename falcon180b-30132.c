//Falcon-180B DATASET v1.0 Category: System event logger ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 100
#define EVENT_TYPE_INFO 0
#define EVENT_TYPE_WARNING 1
#define EVENT_TYPE_ERROR 2

struct event_log {
    char message[100];
    int type;
    time_t timestamp;
};

void add_event(struct event_log* log, char* message, int type) {
    strncpy(log->message, message, sizeof(log->message));
    log->type = type;
    log->timestamp = time(NULL);
}

void print_events(struct event_log* log, int num_events) {
    printf("Event Log:\n");
    printf("---------------------------\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s (%d) - %s\n", (log[i].type == EVENT_TYPE_INFO)? "INFO" : ((log[i].type == EVENT_TYPE_WARNING)? "WARNING" : "ERROR"), log[i].type, ctime(&log[i].timestamp));
    }
}

int main() {
    struct event_log log[MAX_LOG_SIZE];
    int num_events = 0;

    add_event(&log[num_events], "Program started", EVENT_TYPE_INFO);
    num_events++;

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Add an event\n");
        printf("2. Print the event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter message: ");
                char message[100];
                scanf("%s", message);
                printf("Enter event type (0 for INFO, 1 for WARNING, 2 for ERROR): ");
                int type;
                scanf("%d", &type);
                add_event(&log[num_events], message, type);
                num_events++;
                break;
            case 2:
                print_events(log, num_events);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}