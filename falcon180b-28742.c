//Falcon-180B DATASET v1.0 Category: System event logger ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int main() {
    FILE *log_file;
    Event events[MAX_EVENTS];
    int num_events = 0;
    char log_path[128];

    if (getcwd(log_path, sizeof(log_path))!= NULL) {
        strcat(log_path, "/event_log.txt");
    } else {
        strcpy(log_path, "event_log.txt");
    }

    log_file = fopen(log_path, "w");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Enter an event (or type 'q' to quit):\n");
        fgets(events[num_events].message, MAX_EVENT_SIZE, stdin);

        if (strncmp(events[num_events].message, "q", 1) == 0) {
            break;
        }

        events[num_events].timestamp = time(NULL);
        num_events++;

        if (num_events >= MAX_EVENTS) {
            printf("Error: Event buffer full. Please quit and restart the program.\n");
            break;
        }
    }

    fclose(log_file);

    log_file = fopen(log_path, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file for appending.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_events; i++) {
        fprintf(log_file, "%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }

    fclose(log_file);

    printf("Event logging complete.\n");

    return 0;
}