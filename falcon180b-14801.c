//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 512

typedef struct {
    char timestamp[26];
    char event[MAX_ENTRY_LENGTH];
} Event;

int main() {
    FILE *file;
    char filename[50] = "event_log.txt";
    Event events[MAX_ENTRIES];
    int num_events = 0;

    if ((file = fopen(filename, "a")) == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    while (1) {
        printf("Enter event (or type 'quit' to exit): ");
        fflush(stdout);
        if (fgets(events[num_events].event, MAX_ENTRY_LENGTH, stdin) == NULL) {
            break;
        }

        if (strcmp(events[num_events].event, "quit") == 0) {
            break;
        }

        time_t now = time(NULL);
        strftime(events[num_events].timestamp, 26, "%Y-%m-%d %H:%M:%S", localtime(&now));
        num_events++;

        if (num_events >= MAX_ENTRIES) {
            printf("Error: Maximum number of events reached. Exiting...\n");
            break;
        }
    }

    fprintf(file, "-----------------------------------------------------\n");
    fprintf(file, "Event Log - %s\n", filename);
    fprintf(file, "-----------------------------------------------------\n");

    for (int i = 0; i < num_events; i++) {
        fprintf(file, "%s - %s\n", events[i].timestamp, events[i].event);
    }

    fprintf(file, "-----------------------------------------------------\n");
    fprintf(file, "End of log\n");
    fprintf(file, "-----------------------------------------------------\n");

    fclose(file);

    return 0;
}