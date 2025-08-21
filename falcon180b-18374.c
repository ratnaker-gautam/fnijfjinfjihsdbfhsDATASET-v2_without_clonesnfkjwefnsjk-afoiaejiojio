//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 128
#define MAX_EVENT_LIST 1000
#define MAX_EVENT_NAME 32
#define MAX_EVENT_VALUE 256

typedef struct {
    char name[MAX_EVENT_NAME];
    char value[MAX_EVENT_VALUE];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENT_LIST];
    int count;
} EventList;

void event_list_init(EventList* list) {
    list->count = 0;
}

int event_list_add(EventList* list, const char* name, const char* value) {
    if (list->count >= MAX_EVENT_LIST) {
        return -1;
    }

    strncpy(list->events[list->count].name, name, MAX_EVENT_NAME);
    strncpy(list->events[list->count].value, value, MAX_EVENT_VALUE);
    list->events[list->count].timestamp = time(NULL);

    list->count++;
    return 0;
}

void event_list_print(const EventList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s: %s (%ld)\n", list->events[i].name, list->events[i].value, list->events[i].timestamp);
    }
}

int main() {
    EventList event_list;
    event_list_init(&event_list);

    event_list_add(&event_list, "Program start", "");

    int num1 = 10, num2 = 20;
    int sum = num1 + num2;

    char buffer[MAX_EVENT_VALUE];
    snprintf(buffer, MAX_EVENT_VALUE, "Sum: %d", sum);
    event_list_add(&event_list, "Sum calculation", buffer);

    event_list_print(&event_list);

    return 0;
}