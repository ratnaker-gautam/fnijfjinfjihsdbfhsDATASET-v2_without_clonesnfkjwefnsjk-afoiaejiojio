//Falcon-180B DATASET v1.0 Category: System event logger ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int main() {
    FILE *file;
    Event events[MAX_EVENTS];
    int num_events = 0;
    char input[MAX_EVENT_SIZE];
    time_t current_time;

    time(&current_time);
    strftime(input, MAX_EVENT_SIZE, "%Y-%m-%d %H:%M:%S", localtime(&current_time));
    printf("Logger started at %s\n", input);

    while (1) {
        printf("Enter event: ");
        fgets(input, MAX_EVENT_SIZE, stdin);
        if (strlen(input) > 0) {
            strcpy(events[num_events].event, input);
            events[num_events].timestamp = time(NULL);
            num_events++;
            if (num_events >= MAX_EVENTS) {
                printf("Maximum number of events reached.\n");
                break;
            }
        }
    }

    file = fopen("event_log.txt", "w");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    for (int i = 0; i < num_events; i++) {
        fprintf(file, "%s - %ld\n", events[i].event, events[i].timestamp);
    }

    fclose(file);
    printf("Logger stopped at %s\n", input);

    return 0;
}