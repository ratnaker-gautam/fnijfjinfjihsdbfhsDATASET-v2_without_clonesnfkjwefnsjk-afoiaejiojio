//Falcon-180B DATASET v1.0 Category: System event logger ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 512
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int main() {
    FILE *event_file;
    char filename[64];
    time_t current_time;
    Event events[MAX_EVENTS];
    int event_count = 0;

    printf("Starting event logger...\n");

    while (1) {
        time(&current_time);
        sprintf(filename, "event_%ld.txt", current_time);
        event_file = fopen(filename, "a");

        if (event_file == NULL) {
            printf("Error: Could not open event file.\n");
            exit(1);
        }

        printf("Logging events to file %s...\n", filename);

        while (1) {
            printf("Enter event (or leave blank to stop logging): ");
            fgets(events[event_count].event, MAX_EVENT_SIZE, stdin);

            if (strlen(events[event_count].event) == 0) {
                break;
            }

            events[event_count].timestamp = current_time;
            event_count++;

            if (event_count == MAX_EVENTS) {
                printf("Event buffer full. Stopping logging.\n");
                break;
            }
        }

        fprintf(event_file, "Timestamp: %s\n", ctime(&current_time));
        fprintf(event_file, "Events:\n");

        for (int i = 0; i < event_count; i++) {
            fprintf(event_file, "%s\n", events[i].event);
        }

        fprintf(event_file, "\n");
        fclose(event_file);

        printf("Logging complete.\n");
    }

    return 0;
}