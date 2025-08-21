//Falcon-180B DATASET v1.0 Category: System event logger ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define MAX_EVENTS 1000
#define EVENT_FILE "/var/log/events.log"

typedef struct event_t {
    char message[256];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void log_event(char* message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full. Discarding event: %s\n", message);
        return;
    }

    struct timeval tv;
    gettimeofday(&tv, NULL);
    events[event_count].timestamp = tv.tv_sec;
    strncpy(events[event_count].message, message, 256);
    event_count++;
}

void write_events_to_file() {
    int fd = open(EVENT_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) {
        fprintf(stderr, "Failed to open event file: %s\n", strerror(errno));
        return;
    }

    for (int i = 0; i < event_count; i++) {
        char event_str[512];
        snprintf(event_str, 512, "%s (%ld)\n", events[i].message, events[i].timestamp);
        write(fd, event_str, strlen(event_str));
    }

    close(fd);
}

int main() {
    log_event("Program started");

    // Your program logic here

    log_event("Program finished");
    write_events_to_file();

    return 0;
}