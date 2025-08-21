//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} log_entry_t;

log_entry_t log[MAX_LOG_SIZE];
int log_index = 0;

void log_event(const char* event) {
    if (log_index >= MAX_LOG_SIZE) {
        printf("Log is full!\n");
        return;
    }

    strncpy(log[log_index].event, event, MAX_EVENT_SIZE);
    log[log_index].timestamp = time(NULL);
    log_index++;
}

void print_log() {
    printf("Log:\n");
    for (int i = 0; i < log_index; i++) {
        printf("%s - %s\n", log[i].event, ctime(&log[i].timestamp));
    }
}

int main() {
    srand(time(NULL));

    log_event("Program started");

    int num_events = rand() % 10 + 1;
    for (int i = 0; i < num_events; i++) {
        char event[MAX_EVENT_SIZE];
        sprintf(event, "Event %d", i+1);
        log_event(event);
        sleep(1);
    }

    print_log();

    return 0;
}