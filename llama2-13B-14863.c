//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_EVENTS 1000
#define MAX_STR_LEN 256

typedef struct {
    char *name;
    char *description;
    int count;
} event_t;

static event_t events[MAX_EVENTS];
static int curr_event = 0;

void log_event(const char *name, const char *description) {
    event_t *event = &events[curr_event];
    event->name = name;
    event->description = description;
    event->count = 1;
    curr_event = (curr_event + 1) % MAX_EVENTS;
}

void log_error(const char *message) {
    log_event("Error", message);
}

void log_info(const char *message) {
    log_event("Info", message);
}

void log_debug(const char *message) {
    log_event("Debug", message);
}

void print_stats() {
    int i;
    for (i = 0; i < MAX_EVENTS; i++) {
        if (events[i].name != NULL) {
            printf("%d. %s (%d times)\n", i, events[i].name, events[i].count);
        }
    }
}

int main() {
    srand(time(NULL));

    log_info("Starting program");

    for (int i = 0; i < 100; i++) {
        char *message = malloc(rand() % 10 + 1);
        log_info(message);
        free(message);
    }

    log_error("Random error occurred");

    log_debug("Debug message");

    print_stats();

    return 0;
}