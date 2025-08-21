//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: sophisticated
// system_event_logger.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef struct {
    char timestamp[24];
    char event_type[32];
    char message[BUFFER_SIZE];
} Event;

void log_event(Event *event) {
    FILE *fp;
    char filename[32];
    snprintf(filename, sizeof(filename), "log_%s.txt", event->timestamp);
    fp = fopen(filename, "a");
    if (fp == NULL) {
        perror("Failed to open log file");
        exit(1);
    }
    fprintf(fp, "%s: %s\n", event->timestamp, event->message);
    fclose(fp);
}

int main(int argc, char **argv) {
    Event event;
    time_t now;
    struct tm *tm;
    char *event_type;
    char *message;

    // Initialize event type and message
    event_type = "SYSTEM_EVENT";
    message = "System event has occurred";

    // Get current time
    time(&now);
    tm = localtime(&now);

    // Set event timestamp
    strftime(event.timestamp, sizeof(event.timestamp), "%Y-%m-%d %H:%M:%S", tm);

    // Set event type and message
    strncpy(event.event_type, event_type, sizeof(event.event_type));
    strncpy(event.message, message, sizeof(event.message));

    // Log event
    log_event(&event);

    return 0;
}