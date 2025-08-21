//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define MAX_LOG_EVENTS 1000
#define MAX_EVENT_LENGTH 1024

typedef struct {
    time_t timestamp;
    int event_type;
    char event_message[MAX_EVENT_LENGTH];
} LogEvent;

int log_event_count = 0;
LogEvent log_events[MAX_LOG_EVENTS];

void log_event(int event_type, const char* event_message) {
    if (log_event_count >= MAX_LOG_EVENTS) {
        printf("Event log is full. Cannot log event.\n");
        return;
    }

    time_t timestamp = time(NULL);
    strcpy(log_events[log_event_count].event_message, event_message);
    log_events[log_event_count].timestamp = timestamp;
    log_events[log_event_count].event_type = event_type;
    log_event_count++;
}

void print_event_log() {
    if (log_event_count == 0) {
        printf("Event log is empty.\n");
        return;
    }

    printf("Event log:\n");
    printf("-------------------------------\n");
    printf("Timestamp\tEvent Type\tMessage\n");
    printf("-------------------------------\n");

    for (int i = 0; i < log_event_count; i++) {
        printf("%ld\t%d\t%s\n", log_events[i].timestamp, log_events[i].event_type, log_events[i].event_message);
    }
}

int main() {
    log_event(1, "Program started");

    int a = 10;
    int b = 20;
    int c = a + b;

    log_event(2, "Performed addition");

    double pi = 3.14159265358979323846;
    double radius = 5.0;
    double area = pi * radius * radius;

    log_event(3, "Calculated area of circle");

    char* message = "Hello, world!";
    int message_length = strlen(message);

    log_event(4, message);

    print_event_log();

    return 0;
}