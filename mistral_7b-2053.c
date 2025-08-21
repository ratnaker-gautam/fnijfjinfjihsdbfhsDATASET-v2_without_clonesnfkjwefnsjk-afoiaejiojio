//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_LINE_LEN 1024
#define MAX_EVENTS 100

typedef struct {
    time_t timestamp;
    char message[MAX_LINE_LEN];
} EventLogEntry;

void log_event(const char* message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Unable to open log file!\n");
        return;
    }

    time_t current_time = time(NULL);
    EventLogEntry entry = {current_time, message};

    size_t written = fwrite(&entry, sizeof(EventLogEntry), 1, log_file);
    if (written != 1) {
        fprintf(stderr, "Error writing to log file!\n");
    } else {
        printf("Event logged at %s: %s\n", ctime(&current_time), message);
    }

    fclose(log_file);
}

int main(void) {
    srand(time(NULL));

    for (int i = 0; i < MAX_EVENTS; i++) {
        char event_message[MAX_LINE_LEN];
        int length = rand() % 50 + 10;

        snprintf(event_message, sizeof(event_message), "Event %d: This is a super exciting event message with a length of %d bytes!\n", i, length);

        log_event(event_message);
        sleep(rand() % 5 + 1); // Sleep for a random amount of time between events
    }

    printf("Done logging %d events!\n", MAX_EVENTS);
    return EXIT_SUCCESS;
}