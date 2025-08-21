//Falcon-180B DATASET v1.0 Category: System event logger ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_SIZE (10 * 1024 * 1024) // 10MB
#define EVENT_FILE_NAME "event.log"

typedef struct {
    char event_type[64];
    char event_message[MAX_LINE_LENGTH];
    time_t event_timestamp;
} Event;

void log_event(const char* event_type, const char* event_message) {
    Event event = {0};
    strncpy(event.event_type, event_type, sizeof(event.event_type));
    strncpy(event.event_message, event_message, sizeof(event.event_message));
    event.event_timestamp = time(NULL);

    FILE* event_file = fopen(EVENT_FILE_NAME, "a");
    if (event_file == NULL) {
        printf("Unable to open event file for writing.\n");
        return;
    }

    if (fwrite(&event, sizeof(Event), 1, event_file)!= 1) {
        printf("Unable to write event to file.\n");
    }

    fclose(event_file);
}

void print_event(const Event* event) {
    printf("Event Type: %s\n", event->event_type);
    printf("Event Message: %s\n", event->event_message);
    printf("Event Timestamp: %s\n\n", ctime(&event->event_timestamp));
}

void clear_event_file() {
    FILE* event_file = fopen(EVENT_FILE_NAME, "w");
    if (event_file == NULL) {
        printf("Unable to open event file for writing.\n");
        return;
    }

    fclose(event_file);
}

int main() {
    log_event("Program Start", "Starting the program...");

    // Your program code goes here

    log_event("Program Exit", "Exiting the program...");

    return 0;
}