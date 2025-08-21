//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024

// Struct to hold event information
typedef struct {
    char event_type[20];
    char event_message[MAX_EVENT_SIZE];
    time_t event_time;
} Event;

// Function to log an event
void log_event(Event *event) {
    FILE *log_file;
    log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open event log file.\n");
        exit(1);
    }
    fprintf(log_file, "Event Type: %s\n", event->event_type);
    fprintf(log_file, "Event Message: %s\n", event->event_message);
    fprintf(log_file, "Event Time: %s", ctime(&event->event_time));
    fclose(log_file);
}

// Function to generate a random event message
void generate_event_message(char *message) {
    int i;
    for (i = 0; i < strlen(message); i++) {
        message[i] = rand() % 26 + 'a';
    }
    message[strlen(message)] = '\0';
}

int main() {
    Event event;
    srand(time(NULL));

    // Generate a random event type
    strcpy(event.event_type, "Random Event");

    // Generate a random event message
    char message[MAX_EVENT_SIZE];
    generate_event_message(message);
    strcpy(event.event_message, message);

    // Log the event
    log_event(&event);

    return 0;
}