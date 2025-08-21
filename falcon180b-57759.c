//Falcon-180B DATASET v1.0 Category: System event logger ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 80

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Event;

void log_event(Event *event) {
    FILE *log_file;
    log_file = fopen("event_log.txt", "a+");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - %s\n", ctime(&event->timestamp), event->entry);
    fclose(log_file);
}

int main() {
    Event event_buffer[MAX_ENTRIES];
    int event_count = 0;

    printf("Event Logger started.\n");

    while (1) {
        printf("Enter event to log (or press enter to exit):\n");
        fgets(event_buffer[event_count].entry, MAX_ENTRY_LENGTH, stdin);

        if (strlen(event_buffer[event_count].entry) == 0) {
            break;
        }

        event_buffer[event_count].timestamp = time(NULL);
        log_event(&event_buffer[event_count]);
        event_count++;

        if (event_count >= MAX_ENTRIES) {
            event_count = 0;
        }
    }

    printf("Event Logger stopped.\n");
    return 0;
}