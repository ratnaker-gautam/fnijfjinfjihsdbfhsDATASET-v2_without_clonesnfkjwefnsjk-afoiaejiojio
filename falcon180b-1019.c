//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_MSG_LEN 512

typedef struct event_t {
    time_t timestamp;
    char message[MAX_MSG_LEN];
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* msg) {
    time_t now = time(NULL);

    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event log is full, dropping event.\n");
        return;
    }

    events[event_count].timestamp = now;
    strncpy(events[event_count].message, msg, MAX_MSG_LEN - 1);
    events[event_count].message[MAX_MSG_LEN - 1] = '\0';

    event_count++;
}

void print_events() {
    for (int i = 0; i < event_count; i++) {
        printf("%.24s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    log_event("Program started");

    int choice;
    while (1) {
        printf("\nSelect an option:\n");
        printf("1. Log event\n");
        printf("2. Print events\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char msg[MAX_MSG_LEN];
            printf("Enter event message: ");
            fgets(msg, MAX_MSG_LEN, stdin);
            log_event(msg);
            break;

        case 2:
            print_events();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid option\n");
        }
    }

    return 0;
}