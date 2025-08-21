//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define LOG_FILE "event.log"

typedef struct {
    time_t timestamp;
    pid_t pid;
    char message[1024];
} log_entry;

void log_message(const char *message) {
    log_entry entry;
    time_t now;

    time(&now);
    entry.timestamp = now;
    entry.pid = getpid();
    strcpy(entry.message, message);

    int fd = open(LOG_FILE, O_WRONLY | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    ssize_t written = write(fd, &entry, sizeof(entry));
    if (written != sizeof(entry)) {
        perror("Error writing to log file");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

int main() {
    log_message("The universe was created.\n");
    sleep(1);
    log_message("A star was born.\n");
    sleep(1);
    log_message("Planets aligned.\n");
    sleep(1);
    log_message("Life emerged.\n");
    sleep(1);
    log_message("Humans discovered fire.\n");
    sleep(1);
    log_message("The first computer was built.\n");
    sleep(1);
    log_message("The event logger program was compiled and run.\n");

    return EXIT_SUCCESS;
}