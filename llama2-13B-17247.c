//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define EVENT_COUNT 10
#define EVENT_BUFFER_SIZE 100

typedef struct {
    int type;
    char message[100];
} event_t;

event_t events[EVENT_COUNT];
int head = 0;
int tail = 0;

void log_event(int type, const char* message) {
    event_t new_event;
    new_event.type = type;
    strcpy(new_event.message, message);

    if (tail == EVENT_COUNT) {
        // Wrap around to the beginning of the buffer
        tail = 0;
    }

    events[tail++] = new_event;
}

void print_events() {
    int i;
    for (i = head; i < tail; i++) {
        printf("%d: %s\n", events[i].type, events[i].message);
    }

    // Reset the tail to the beginning of the buffer
    tail = head;
}

int main() {
    srand(time(NULL));

    log_event(1, "Event 1 occurred at random time");
    log_event(2, "Event 2 occurred at a predictable time");
    log_event(3, "Event 3 occurred at an irregular interval");

    print_events();

    return 0;
}