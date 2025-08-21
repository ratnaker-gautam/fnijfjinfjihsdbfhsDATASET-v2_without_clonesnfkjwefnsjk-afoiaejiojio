//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 100

typedef struct {
    time_t timestamp;
    char ip[16];
    char event[EVENT_SIZE];
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void add_event(const char* ip, const char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full\n");
        return;
    }

    strncpy(events[event_count].ip, ip, 16);
    strncpy(events[event_count].event, event, EVENT_SIZE);
    events[event_count].timestamp = time(NULL);

    event_count++;
}

void display_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", events[i].ip, events[i].event);
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        int rand_ip[4] = { rand() % 256, rand() % 256, rand() % 256, rand() % 256 };
        char ip_str[16];
        sprintf(ip_str, "%d.%d.%d.%d", rand_ip[0], rand_ip[1], rand_ip[2], rand_ip[3]);

        int rand_event = rand() % 3;
        switch (rand_event) {
            case 0:
                add_event(ip_str, "Login attempt");
                break;
            case 1:
                add_event(ip_str, "File access");
                break;
            case 2:
                add_event(ip_str, "Network connection");
                break;
        }

        if (event_count >= MAX_EVENTS) {
            display_events();
            event_count = 0;
        }
    }

    return 0;
}