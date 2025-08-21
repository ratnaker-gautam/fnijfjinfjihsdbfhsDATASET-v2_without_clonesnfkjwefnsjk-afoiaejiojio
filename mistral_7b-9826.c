//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 1024
#define MAX_EVENT_NUM 100

struct Event {
    char description[MAX_EVENT_SIZE];
    struct timeval time;
};

struct Event events[MAX_EVENT_NUM];
int event_count = 0;

void log_event(const char* description) {
    struct timeval tv;
    gettimeofday(&tv, NULL);

    if (event_count >= MAX_EVENT_NUM) {
        printf("Warning: Event log is full.\n");
        return;
    }

    strncpy(events[event_count].description, description, MAX_EVENT_SIZE);
    events[event_count].time = tv;

    event_count++;

    int fd = open(LOG_FILE, O_WRONLY | O_APPEND);
    if (fd < 0) {
        perror("Error opening log file");
        return;
    }

    char log_entry[MAX_EVENT_SIZE + 32];
    snprintf(log_entry, sizeof(log_entry),
             "%ld.%06ld: %s\n", (long)tv.tv_sec, (long)tv.tv_usec, description);

    write(fd, log_entry, strlen(log_entry));
    close(fd);

    printf("Logged event: %s\n", description);
}

int main() {
    log_event("System started");
    sleep(1);

    for (int i = 0; i < 5; i++) {
        log_event(sprintf("Process %d created", getpid()));
        sleep(1);

        pid_t child = fork();
        if (child < 0) {
            perror("Error forking process");
            exit(1);
        } else if (child > 0) {
            wait(NULL);
        } else {
            log_event("Child process created");
            sleep(1);
            exit(0);
        }
    }

    log_event("System shutting down");

    return 0;
}