//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

#define LOG_FILE "event.log"
#define MAX_EVENT_LENGTH 1024
#define MAX_LOG_FILE_SIZE 1024 * 1024

struct log_entry {
    time_t timestamp;
    char message[MAX_EVENT_LENGTH];
};

void create_log_file() {
    int log_file_fd = open(LOG_FILE, O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (log_file_fd == -1) {
        fprintf(stderr, "Failed to create log file.\n");
        exit(EXIT_FAILURE);
    }
    fchmod(log_file_fd, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
}

void log_event(const char *message) {
    int log_file_fd = open(LOG_FILE, O_RDWR | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (log_file_fd == -1) {
        fprintf(stderr, "Failed to open log file for writing.\n");
        exit(EXIT_FAILURE);
    }

    struct stat st;
    if (fstat(log_file_fd, &st) == -1) {
        fprintf(stderr, "Failed to get file status.\n");
        exit(EXIT_FAILURE);
    }

    if (st.st_size >= MAX_LOG_FILE_SIZE) {
        close(log_file_fd);
        unlink(LOG_FILE);
        create_log_file();
        log_event(message);
        return;
    }

    struct log_entry entry;
    time_t now = time(NULL);
    entry.timestamp = now;
    strcpy(entry.message, message);

    ssize_t bytes_written = write(log_file_fd, &entry, sizeof(entry));
    if (bytes_written != sizeof(entry)) {
        fprintf(stderr, "Failed to write log entry.\n");
        exit(EXIT_FAILURE);
    }

    close(log_file_fd);
}

int main() {
    create_log_file();

    while (1) {
        sleep(1);
        log_event("System is running.");
    }

    return EXIT_SUCCESS;
}