//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100

struct event {
    time_t timestamp;
    char *source;
    char *message;
};

struct event_list {
    struct event events[MAX_EVENTS];
    int count;
};

struct event_list *create_event_list() {
    struct event_list *list = malloc(sizeof(struct event_list));
    if (list == NULL) {
        return NULL;
    }
    list->count = 0;
    return list;
}

void free_event_list(struct event_list *list) {
    for (int i = 0; i < list->count; i++) {
        free(list->events[i].source);
        free(list->events[i].message);
    }
    free(list);
}

int add_event(struct event_list *list, time_t timestamp, char *source, char *message) {
    if (list->count >= MAX_EVENTS) {
        return -1;
    }
    list->events[list->count].timestamp = timestamp;
    list->events[list->count].source = strdup(source);
    list->events[list->count].message = strdup(message);
    list->count++;
    return 0;
}

void print_event_list(struct event_list *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s: %s\n", ctime(&list->events[i].timestamp), list->events[i].message);
    }
}

int main() {
    struct event_list *list = create_event_list();
    if (list == NULL) {
        return EXIT_FAILURE;
    }

    // Add some sample events
    add_event(list, time(NULL), "firewall", "Blocked an attack from 192.168.1.1");
    add_event(list, time(NULL), "web server", "Received a request from 10.0.0.1");
    add_event(list, time(NULL), "intrusion detection system", "Detected an attempt to access sensitive data");

    // Print the list of events
    print_event_list(list);

    // Free the event list
    free_event_list(list);

    return EXIT_SUCCESS;
}