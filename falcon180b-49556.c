//Falcon-180B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENTS 1000
#define EVENT_FILE "event_log.txt"

typedef struct event_s {
    time_t timestamp;
    char message[512];
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void log_event(const char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Event log is full, cannot log more events.\n");
        return;
    }

    struct timeval now;
    gettimeofday(&now, NULL);

    events[num_events].timestamp = now.tv_sec;
    strncpy(events[num_events].message, message, 511);
    events[num_events].message[511] = '\0';

    num_events++;
}

void print_events() {
    printf("Event log:\n");
    printf("-------------------------------\n");
    printf("Time\tMessage\n");
    printf("-------------------------------\n");

    for (int i = 0; i < num_events; i++) {
        struct tm* tm = localtime(&events[i].timestamp);
        char time_str[32];
        strftime(time_str, 32, "%Y-%m-%d %H:%M:%S", tm);

        printf("%s\t%s\n", time_str, events[i].message);
    }
}

int main() {
    int fd = open(EVENT_FILE, O_RDWR|O_CREAT, S_IRUSR|S_IWUSR);
    if (fd == -1) {
        printf("Could not open event log file.\n");
        return 1;
    }

    event_t initial_event = {0};
    initial_event.timestamp = time(NULL);
    strcpy(initial_event.message, "Program started.");
    write(fd, &initial_event, sizeof(event_t));

    log_event("Event 1 logged.");
    log_event("Event 2 logged.");
    log_event("Event 3 logged.");

    print_events();

    close(fd);

    return 0;
}