//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 1024

typedef struct {
    char *name;
    int value;
} event_t;

event_t events[MAX_EVENTS];
int num_events;

void add_event(char *name, int value) {
    if (num_events >= MAX_EVENTS) {
        printf("Too many events\n");
        return;
    }
    events[num_events].name = strdup(name);
    events[num_events].value = value;
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s: %d\n", events[i].name, events[i].value);
    }
}

int main() {
    add_event("login", 1);
    add_event("logout", 2);
    add_event("file_open", 3);
    add_event("file_write", 4);
    add_event("file_delete", 5);

    for (int i = 0; i < 1000; i++) {
        int event_type = rand() % 5;
        switch (event_type) {
            case 0:
                printf("Login event\n");
                break;
            case 1:
                printf("Logout event\n");
                break;
            case 2:
                printf("File open event\n");
                break;
            case 3:
                printf("File write event\n");
                break;
            case 4:
                printf("File delete event\n");
                break;
            default:
                printf("Unknown event\n");
        }
        time_t now = time(NULL);
        struct tm *tm = localtime(&now);
        char timestamp[32];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);
        printf("Timestamp: %s\n", timestamp);
    }

    print_events();
    return 0;
}