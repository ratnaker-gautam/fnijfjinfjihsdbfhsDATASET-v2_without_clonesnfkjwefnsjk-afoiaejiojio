//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LEN 256

typedef struct {
    char time[32];
    char event[MAX_EVENT_LEN];
} EventLogEntry;

EventLogEntry log[MAX_EVENTS];
int log_index = 0;

void log_event(const char *event) {
    if (log_index >= MAX_EVENTS) {
        fprintf(stderr, "Event log is full!\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    strftime(log[log_index].time, sizeof(log[log_index].time), "%Y-%m-%d %H:%M:%S", tm);
    strncpy(log[log_index].event, event, sizeof(log[log_index].event) - 1);
    log[log_index].event[sizeof(log[log_index].event) - 1] = '\0';

    log_index++;
}

void print_log() {
    if (log_index == 0) {
        printf("Event log is empty.\n");
        return;
    }

    printf("\nEvent Log -\n");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < log_index; i++) {
        printf("%s | %s\n", log[i].time, log[i].event);
    }
    printf("--------------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <event> [<event> ...]\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        log_event(argv[i]);
    }

    print_log();

    return 0;
}