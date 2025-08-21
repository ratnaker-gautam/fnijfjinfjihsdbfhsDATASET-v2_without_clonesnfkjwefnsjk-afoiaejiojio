//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define LOG_FILE "event_log.txt"
#define BUFFER_SIZE 4096
#define LOG_PERMISSIONS S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH

typedef struct {
    uint64_t timestamp;
    int event_type;
    char message[BUFFER_SIZE];
} log_entry;

int create_log_file() {
    int fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_TRUNC, LOG_PERMISSIONS);
    if (fd < 0) {
        perror("Failed to open log file");
        return -1;
    }
    return fd;
}

void log_event(int event_type, const char* message) {
    int fd = open(LOG_FILE, O_WRONLY | O_APPEND, LOG_PERMISSIONS);
    if (fd < 0) {
        perror("Failed to open log file");
        return;
    }

    struct tm current_time;
    time_t current_time_stamp;

    time(&current_time_stamp);
    localtime_r(&current_time_stamp, &current_time);

    log_entry entry;
    entry.timestamp = current_time_stamp;
    entry.event_type = event_type;
    strcpy(entry.message, message);

    size_t bytes_written = write(fd, &entry, sizeof(log_entry));
    if (bytes_written != sizeof(log_entry)) {
        perror("Failed to write to log file");
    }
    close(fd);
}

void event_logger_init() {
    int fd = create_log_file();
    if (fd < 0) {
        fprintf(stderr, "Failed to initialize event logger\n");
        exit(EXIT_FAILURE);
    }
    printf("Event logger initialized successfully\n");
}

void log_event_type_1(const char* message) {
    log_event(1, message);
}

void log_event_type_2(const char* message) {
    log_event(2, message);
}

int main() {
    event_logger_init();

    log_event_type_1("Event type 1: System started\n");

    sleep(5);

    log_event_type_2("Event type 2: User logged in\n");

    return EXIT_SUCCESS;
}