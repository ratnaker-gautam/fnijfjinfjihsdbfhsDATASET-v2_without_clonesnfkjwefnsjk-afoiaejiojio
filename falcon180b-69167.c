//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SIZE 1024
#define IP_SIZE 16
#define PORT_SIZE 6
#define MAX_EVENTS 100

typedef struct {
    char ip[IP_SIZE];
    char port[PORT_SIZE];
    int count;
    time_t last_seen;
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void add_event(char* ip, char* port) {
    event_t* event = NULL;
    int i;

    for (i = 0; i < event_count; i++) {
        if (strcmp(events[i].ip, ip) == 0 && strcmp(events[i].port, port) == 0) {
            event = &events[i];
            break;
        }
    }

    if (event == NULL) {
        if (event_count >= MAX_EVENTS) {
            printf("Event table is full. Cannot add more events.\n");
            return;
        }

        event = &events[event_count];
        event_count++;
    }

    strcpy(event->ip, ip);
    strcpy(event->port, port);
    event->count++;
    event->last_seen = time(NULL);
}

void print_events() {
    int i;

    for (i = 0; i < event_count; i++) {
        printf("%-15s %-6s %d\n", events[i].ip, events[i].port, events[i].count);
    }
}

int main() {
    char line[MAX_SIZE];
    char ip[IP_SIZE];
    char port[PORT_SIZE];
    int count = 0;

    while (fgets(line, MAX_SIZE, stdin)!= NULL) {
        count++;

        if (count % 1000 == 0) {
            print_events();
        }

        char* token = strtok(line, " ");
        while (token!= NULL) {
            if (strcmp(token, "attack") == 0) {
                token = strtok(NULL, " ");
                strcpy(ip, token);
                token = strtok(NULL, " ");
                strcpy(port, token);
                add_event(ip, port);
            }

            token = strtok(NULL, " ");
        }
    }

    return 0;
}