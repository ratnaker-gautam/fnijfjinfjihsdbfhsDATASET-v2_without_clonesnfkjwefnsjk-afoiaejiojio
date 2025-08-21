//Falcon-180B DATASET v1.0 Category: System event logger ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct event_s {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int current_event = 0;

void log_event(const char* msg) {
    event_t* e = &events[current_event % MAX_EVENTS];
    strncpy(e->message, msg, MAX_EVENT_SIZE - 1);
    e->message[MAX_EVENT_SIZE - 1] = 0;
    e->timestamp = time(NULL);
    current_event++;
}

void print_events() {
    for (int i = 0; i < MAX_EVENTS; i++) {
        event_t* e = &events[(current_event - 1 - i) % MAX_EVENTS];
        printf("%s @ %s\n", e->message, ctime(&e->timestamp));
    }
}

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);

    log_event("Program started");

    int choice;
    while (1) {
        printf("\nEnter your choice:\n");
        printf("1. Log event\n");
        printf("2. Print events\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter event message: ");
            char msg[MAX_EVENT_SIZE];
            fgets(msg, MAX_EVENT_SIZE, stdin);
            log_event(msg);
            break;

        case 2:
            print_events();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}