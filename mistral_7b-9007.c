//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LEN 256
#define LOG_FILE "event_log.txt"

typedef struct {
    char time[32];
    char event[MAX_EVENT_LEN];
} EventLog;

void log_event(char *event) {
    FILE *log_file = fopen(LOG_FILE, "a");
    EventLog current_event;
    time_t now;

    if (log_file == NULL) {
        printf("Error: Could not open log file!\n");
        exit(EXIT_FAILURE);
    }

    time(&now);
    strftime(current_event.time, sizeof(current_event.time), "%Y-%m-%d %H:%M:%S", localtime(&now));

    strcpy(current_event.event, event);

    fwrite(&current_event, sizeof(EventLog), 1, log_file);
    printf("Event logged: %s\n", event);
    fclose(log_file);
}

int main(void) {
    int i;
    char event[MAX_EVENT_LEN];

    printf("\n*** EXCITING EVENT LOGGER PROGRAM ***\n");
    printf("* Welcome to the amazing world of event logging!\n");
    printf("* This program will record exciting events and store them in a log file.\n");

    for (i = 0; i < MAX_EVENTS; i++) {
        printf("\nEnter event number %d and a description: ", i + 1);
        fgets(event, sizeof(event), stdin);
        event[strcspn(event, "\n")] = '\0'; // Remove newline character

        log_event(event);
    }

    printf("\n\nEvent logging completed! Check the log file for details.\n");
    return EXIT_SUCCESS;
}