//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 32

typedef struct {
    uint8_t type;
    char message[EVENT_SIZE];
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void log_event(uint8_t type, char* message) {
    if (event_count >= MAX_EVENTS) {
        return;
    }

    events[event_count].type = type;
    strncpy(events[event_count].message, message, EVENT_SIZE);
    event_count++;
}

void print_events() {
    int i;

    for (i = 0; i < event_count; i++) {
        printf("Type: %d, Message: %s\n", events[i].type, events[i].message);
    }
}

int main() {
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Simulate system events
    for (i = 0; i < 100; i++) {
        int event_type = rand() % 5;

        switch (event_type) {
            case 0:
                log_event(0, "Login Successful");
                break;
            case 1:
                log_event(1, "Login Failed");
                break;
            case 2:
                log_event(2, "File Accessed");
                break;
            case 3:
                log_event(3, "File Modified");
                break;
            case 4:
                log_event(4, "File Deleted");
                break;
            default:
                break;
        }
    }

    // Print logged events
    print_events();

    return 0;
}