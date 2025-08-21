//Falcon-180B DATASET v1.0 Category: System event logger ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_LENGTH 80

typedef struct {
    char event[EVENT_LENGTH];
    time_t timestamp;
} event_t;

int main() {
    event_t events[MAX_EVENTS];
    int num_events = 0;
    FILE *log_file;
    char log_filename[80];
    time_t current_time;

    printf("Event Logger - Retro Style\n");
    printf("-----------------------------\n");

    while (1) {
        printf("\nEnter event (or type 'log' to save to file): ");
        fflush(stdout);
        fgets(events[num_events].event, EVENT_LENGTH, stdin);

        if (strcmp(events[num_events].event, "log") == 0) {
            break;
        }

        current_time = time(NULL);
        strftime(events[num_events].timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&current_time));
        num_events++;

        if (num_events == MAX_EVENTS) {
            printf("\nEvent buffer full. Please log to file.\n");
        }
    }

    printf("\nSaving event log to file...\n");
    strcpy(log_filename, "event_log_");
    strcat(log_filename, ctime(&current_time));
    strcat(log_filename, ".txt");

    log_file = fopen(log_filename, "w");

    if (log_file == NULL) {
        printf("\nError: could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "Event Log\n");
    fprintf(log_file, "----------------\n");

    for (int i = 0; i < num_events; i++) {
        fprintf(log_file, "%s - %s\n", events[i].event, events[i].timestamp);
    }

    fprintf(log_file, "\n");
    fclose(log_file);

    printf("\nEvent log saved to file: %s\n", log_filename);
    printf("Thank you for using Event Logger - Retro Style!\n");

    return 0;
}