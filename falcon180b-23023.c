//Falcon-180B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 200

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

int main() {
    FILE *log_file;
    struct event events[MAX_EVENTS];
    int num_events = 0;
    char input_buffer[MAX_EVENT_LENGTH];

    log_file = fopen("event_log.txt", "w");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    while (1) {
        printf("Enter an event message (or type 'quit' to exit): ");
        fgets(input_buffer, MAX_EVENT_LENGTH, stdin);

        if (strcmp(input_buffer, "quit") == 0) {
            break;
        }

        if (num_events >= MAX_EVENTS) {
            printf("Error: Maximum number of events reached.\n");
            continue;
        }

        strcpy(events[num_events].message, input_buffer);
        events[num_events].timestamp = time(NULL);
        num_events++;
    }

    fclose(log_file);

    log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    for (int i = 0; i < num_events; i++) {
        fprintf(log_file, "%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }

    fclose(log_file);

    return 0;
}