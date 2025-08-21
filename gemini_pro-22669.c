//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

#define LOG_FILE "/var/log/ids.log"
#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 1024

typedef struct {
    time_t timestamp;
    char *event;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void log_event(char *event) {
    if (num_events >= MAX_EVENTS) {
        // Log buffer is full, discard the oldest event
        memmove(events, events + 1, (num_events - 1) * sizeof(event_t));
        num_events--;
    }

    events[num_events].timestamp = time(NULL);
    events[num_events].event = strdup(event);
    num_events++;
}

void sig_handler(int sig) {
    int fd;

    fd = open(LOG_FILE, O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    for (int i = 0; i < num_events; i++) {
        char buf[MAX_EVENT_SIZE];

        snprintf(buf, MAX_EVENT_SIZE, "%ld: %s\n", events[i].timestamp, events[i].event);
        write(fd, buf, strlen(buf));
    }

    close(fd);

    exit(0);
}

int main() {
    int fd;

    fd = open("/var/log/auth.log", O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    signal(SIGINT, sig_handler);

    while (1) {
        char buf[MAX_EVENT_SIZE];
        int n;

        n = read(fd, buf, MAX_EVENT_SIZE);
        if (n < 0) {
            perror("read");
            exit(1);
        } else if (n == 0) {
            sleep(1);
            continue;
        }

        buf[n] = '\0';

        if (strstr(buf, "Failed password for") != NULL) {
            log_event(buf);
        }
    }

    close(fd);

    return 0;
}