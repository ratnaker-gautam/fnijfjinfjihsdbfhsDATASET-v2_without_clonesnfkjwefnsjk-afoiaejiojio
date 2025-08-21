//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRY_SIZE 500
#define EVENT_TYPE_INFO 0
#define EVENT_TYPE_WARNING 1
#define EVENT_TYPE_ERROR 2

typedef struct {
    char event_type;
    char event_message[MAX_LOG_ENTRY_SIZE];
    time_t event_time;
} log_entry_t;

void log_event(int event_type, char* event_message) {
    log_entry_t new_entry;
    new_entry.event_type = event_type;
    strncpy(new_entry.event_message, event_message, MAX_LOG_ENTRY_SIZE);
    new_entry.event_time = time(NULL);

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: could not open event log file.\n");
        return;
    }

    fprintf(log_file, "Event Type: %c\nEvent Message: %s\nEvent Time: %s",
            new_entry.event_type, new_entry.event_message, ctime(&new_entry.event_time));

    fclose(log_file);
}

int main() {
    int i;
    char message[MAX_LOG_ENTRY_SIZE];

    log_event(EVENT_TYPE_INFO, "Program started");

    for (i = 0; i < 10; i++) {
        sprintf(message, "Loop %d completed", i);
        log_event(EVENT_TYPE_INFO, message);
        sleep(1);
    }

    log_event(EVENT_TYPE_WARNING, "Program encountered a warning");

    log_event(EVENT_TYPE_ERROR, "Program encountered an error");

    return 0;
}