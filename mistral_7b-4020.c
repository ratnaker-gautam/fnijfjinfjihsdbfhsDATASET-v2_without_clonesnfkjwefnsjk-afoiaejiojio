//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define LOG_FILE "shannon_log.txt"
#define LOG_PERM 0644

typedef struct {
    time_t timestamp;
    int event_id;
    char event_message[100];
} log_entry;

void log_event(int event_id, char* event_message) {
    log_entry entry;
    int log_file_fd;

    time(&entry.timestamp);

    entry.event_id = event_id;
    strcpy(entry.event_message, event_message);

    log_file_fd = open(LOG_FILE, O_RDWR | O_CREAT | O_APPEND, LOG_PERM);

    if (log_file_fd < 0) {
        perror("Error opening log file");
        exit(1);
    }

    write(log_file_fd, &entry, sizeof(entry));
    close(log_file_fd);
}

void event_1() {
    log_event(1, "Event 1 occurred.");
}

void event_2() {
    log_event(2, "Event 2 occurred.");
}

void event_3() {
    log_event(3, "Event 3 occurred.");
}

int main() {
    srand(time(NULL));

    int random_event = rand() % 4;

    switch (random_event) {
        case 0:
            event_1();
            break;
        case 1:
            event_2();
            break;
        case 2:
            event_3();
            break;
        case 3:
            event_1();
            event_2();
            event_3();
            break;
        default:
            event_1();
            break;
    }

    return 0;
}