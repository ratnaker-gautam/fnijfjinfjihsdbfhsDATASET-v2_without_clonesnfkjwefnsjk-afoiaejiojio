//Falcon-180B DATASET v1.0 Category: System event logger ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_LENGTH 80

typedef struct {
    char message[EVENT_LENGTH];
    time_t timestamp;
} Event;

void log_event(char* message) {
    Event* event_buffer = (Event*) malloc(sizeof(Event));
    if (event_buffer == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }

    strncpy(event_buffer->message, message, EVENT_LENGTH - 1);
    event_buffer->message[EVENT_LENGTH - 1] = '\0';

    time(&event_buffer->timestamp);

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        free(event_buffer);
        return;
    }

    fprintf(log_file, "%s - %ld\n", event_buffer->message, event_buffer->timestamp);
    fclose(log_file);

    free(event_buffer);
}

int main() {
    srand(time(NULL));

    int event_count = rand() % (MAX_EVENTS + 1);

    for (int i = 0; i < event_count; i++) {
        char* event_message = (char*) malloc(EVENT_LENGTH * sizeof(char));
        if (event_message == NULL) {
            printf("Error: Memory allocation failed.\n");
            return 1;
        }

        sprintf(event_message, "Event %d occurred at %ld", i + 1, time(NULL));
        log_event(event_message);

        free(event_message);
    }

    return 0;
}