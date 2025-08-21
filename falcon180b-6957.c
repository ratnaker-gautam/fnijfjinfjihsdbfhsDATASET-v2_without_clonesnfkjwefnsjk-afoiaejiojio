//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 100

typedef struct {
    char source_ip[16];
    char dest_ip[16];
    char protocol[10];
    char event[MAX_EVENT_LENGTH];
} Event;

int event_count = 0;
int event_index = 0;
Event events[MAX_EVENTS];

void add_event(char* source_ip, char* dest_ip, char* protocol, char* event) {
    if (event_count >= MAX_EVENTS) {
        return;
    }

    strncpy(events[event_count].source_ip, source_ip, 16);
    strncpy(events[event_count].dest_ip, dest_ip, 16);
    strncpy(events[event_count].protocol, protocol, 10);
    strncpy(events[event_count].event, event, MAX_EVENT_LENGTH);

    event_count++;
}

void print_events() {
    printf("Event count: %d\n", event_count);

    if (event_count == 0) {
        printf("No events to display.\n");
        return;
    }

    printf("Source IP\tDestination IP\tProtocol\tEvent\n");

    for (int i = 0; i < event_count; i++) {
        printf("%s\t%s\t%s\t%s\n", events[i].source_ip, events[i].dest_ip, events[i].protocol, events[i].event);
    }
}

int main() {
    add_event("192.168.1.1", "10.0.0.1", "TCP", "SYN scan detected");
    add_event("10.0.0.1", "192.168.1.1", "UDP", "DNS amplification attack");
    add_event("192.168.1.2", "10.0.0.2", "ICMP", "Ping flood detected");

    print_events();

    return 0;
}