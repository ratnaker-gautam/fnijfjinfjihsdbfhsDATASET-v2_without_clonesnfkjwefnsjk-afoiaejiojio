//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_EVENTS 100

typedef struct {
    char *event_type;
    char *source_ip;
    char *destination_ip;
    char *event_time;
    int event_count;
} Event;

void add_event(Event *event_list, int num_events, char *event_type, char *source_ip, char *destination_ip, char *event_time) {
    int i;
    for (i = 0; i < num_events; i++) {
        if (strcmp(event_list[i].event_type, event_type) == 0) {
            event_list[i].event_count++;
            break;
        }
    }
    if (i == num_events) {
        event_list[num_events].event_type = strdup(event_type);
        event_list[num_events].source_ip = strdup(source_ip);
        event_list[num_events].destination_ip = strdup(destination_ip);
        event_list[num_events].event_time = strdup(event_time);
        event_list[num_events].event_count = 1;
        num_events++;
    }
}

void print_event_list(Event *event_list, int num_events) {
    int i;
    for (i = 0; i < num_events; i++) {
        printf("%s - %s - %s - %s - %d\n", event_list[i].event_type, event_list[i].source_ip, event_list[i].destination_ip, event_list[i].event_time, event_list[i].event_count);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *event_type = NULL;
    char *source_ip = NULL;
    char *destination_ip = NULL;
    char *event_time = NULL;
    int num_events = 0;
    Event event_list[MAX_NUM_EVENTS];

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (num_events == MAX_NUM_EVENTS) {
            printf("Maximum number of events reached.\n");
            break;
        }
        if (strstr(line, "login")!= NULL) {
            event_type = strtok(line, " ");
            source_ip = strtok(NULL, " ");
            destination_ip = strtok(NULL, " ");
            event_time = strtok(NULL, " ");
            add_event(event_list, num_events, event_type, source_ip, destination_ip, event_time);
            num_events++;
        } else if (strstr(line, "logout")!= NULL) {
            event_type = strtok(line, " ");
            source_ip = strtok(NULL, " ");
            destination_ip = strtok(NULL, " ");
            event_time = strtok(NULL, " ");
            add_event(event_list, num_events, event_type, source_ip, destination_ip, event_time);
            num_events++;
        }
    }

    print_event_list(event_list, num_events);

    return 0;
}