//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_EVENT_LEN 256
#define LOG_FILE "event.log"

void log_event(char *event) {
    int fd;
    mode_t old_mask;

    if ((fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644)) < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    old_mask = umask(0);
    if (fchmod(fd, 0644) < 0) {
        perror("fchmod");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (write(fd, event, strlen(event)) < 0) {
        perror("write");
        close(fd);
        umask(old_mask);
        exit(EXIT_FAILURE);
    }

    close(fd);
    umask(old_mask);
}

int main() {
    char *events[5] = {
        "Event 1: Program started",
        "Event 2: User logged in",
        "Event 3: File created: file.txt",
        "Event 4: User logged out",
        "Event 5: Program terminated"
    };

    for (int i = 0; i < 5; i++) {
        log_event(events[i]);
        sleep(1);
    }

    return EXIT_SUCCESS;
}