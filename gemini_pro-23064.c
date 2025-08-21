//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define EVENT_LOG_FILE "event.log"
#define EVENT_LOG_MAX_SIZE 1024 * 1024 * 10

typedef struct {
    time_t timestamp;
    int type;
    char message[1024];
} event_log_entry;

int event_log_open(void) {
    int fd;
    fd = open(EVENT_LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) {
        perror("open");
        return -1;
    }
    return fd;
}

void event_log_close(int fd) {
    close(fd);
}

int event_log_write(int fd, event_log_entry *entry) {
    ssize_t n;
    n = write(fd, entry, sizeof(event_log_entry));
    if (n == -1) {
        perror("write");
        return -1;
    }
    return 0;
}

int event_log_main(void) {
    int fd;
    event_log_entry entry;
    fd = event_log_open();
    if (fd == -1) {
        return -1;
    }
    while (1) {
        memset(&entry, 0, sizeof(event_log_entry));
        entry.timestamp = time(NULL);
        entry.type = rand() % 10;
        snprintf(entry.message, sizeof(entry.message), "This is a test event log message. Type: %d", entry.type);
        event_log_write(fd, &entry);
        sleep(1);
    }
    event_log_close(fd);
    return 0;
}

int main(void) {
    return event_log_main();
}