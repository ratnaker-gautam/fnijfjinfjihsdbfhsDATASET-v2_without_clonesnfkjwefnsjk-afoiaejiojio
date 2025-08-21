//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LINE_LEN 100
#define MAX_BUFFER_LEN 5000

struct event_log {
    pid_t pid;
    char event_name[MAX_LINE_LEN];
    int event_type;
    time_t event_time;
};

void log_event(pid_t pid, char* event_name, int event_type, time_t event_time) {
    struct event_log log;
    log.pid = pid;
    strncpy(log.event_name, event_name, MAX_LINE_LEN);
    log.event_type = event_type;
    log.event_time = event_time;

    FILE* log_file = fopen("event_log.txt", "a");
    fprintf(log_file, "%d: %s (%d) at %s\n", pid, log.event_name, log.event_type, ctime(&log.event_time));
    fclose(log_file);
}

int main() {
    pid_t child_pid;
    int status;

    char buffer[MAX_BUFFER_LEN];
    int buffer_len;
    read(0, buffer, MAX_BUFFER_LEN);
    buffer_len = strlen(buffer);

    int i;
    for (i = 0; i < buffer_len; i++) {
        if (buffer[i] == '!') {
            log_event(getpid(), buffer + i + 1, 0, time(NULL));
            buffer_len -= i + 1;
            i = buffer_len;
        } else if (buffer[i] == '@') {
            log_event(getpid(), buffer + i + 1, 1, time(NULL));
            buffer_len -= i + 1;
            i = buffer_len;
        } else if (buffer[i] == '#') {
            log_event(getpid(), buffer + i + 1, 2, time(NULL));
            buffer_len -= i + 1;
            i = buffer_len;
        }
    }

    if (i!= buffer_len) {
        log_event(getpid(), "Unhandled event", 3, time(NULL));
    }

    return 0;
}