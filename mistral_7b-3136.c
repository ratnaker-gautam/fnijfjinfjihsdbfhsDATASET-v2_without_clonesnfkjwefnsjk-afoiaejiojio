//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define LOG_FILE "event.log"
#define LOG_BUFFER_SIZE 256
#define EVENT_TYPE_SIZE 32
#define TIMESTAMP_SIZE 32

typedef struct {
    char timestamp[TIMESTAMP_SIZE];
    char event_type[EVENT_TYPE_SIZE];
    char event_details[200];
} log_entry_t;

void log_event(char *event_type, char *event_details) {
    time_t rawtime;
    struct tm *timeinfo;
    char timestamp[TIMESTAMP_SIZE];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);

    int log_file_fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    log_entry_t log_entry;
    sprintf(log_entry.timestamp, "%s", timestamp);
    sprintf(log_entry.event_type, "%s", event_type);
    strcat(log_entry.event_type, ": ");
    strcat(log_entry.event_type, event_type);
    strcat(log_entry.event_type, " - ");
    strcat(log_entry.event_details, event_details);

    write(log_file_fd, &log_entry, sizeof(log_entry_t));
    close(log_file_fd);
}

int main(int argc, char **argv) {
    int i;

    for (i = 0; i < 10; i++) {
        char event_type[EVENT_TYPE_SIZE];
        char event_details[200];

        sprintf(event_type, "Event %d", i + 1);
        sprintf(event_details, "This is event %d", i + 1);

        log_event(event_type, event_details);
        sleep(1);
    }

    return 0;
}