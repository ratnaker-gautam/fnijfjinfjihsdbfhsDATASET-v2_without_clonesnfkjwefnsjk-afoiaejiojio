//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define MAX_EVENT_SIZE 256
#define EVENT_LOG_FILE "event.log"

typedef struct event_log_entry {
    char timestamp[20];
    char event_type[16];
    char event_data[MAX_EVENT_SIZE];
} event_log_entry;

int create_log_file() {
    int fd = open(EVENT_LOG_FILE, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening log file");
        exit(1);
    }
    return fd;
}

void log_event(int fd, char *event_type, char *event_data) {
    time_t rawtime;
    struct tm *timeinfo;
    char time_buffer[80];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", timeinfo);

    event_log_entry entry;
    strcpy(entry.timestamp, time_buffer);
    strcpy(entry.event_type, event_type);
    strcpy(entry.event_data, event_data);

    size_t entry_size = sizeof(event_log_entry) + strlen(event_data);

    ssize_t written = write(fd, &entry, entry_size);
    if (written != entry_size) {
        perror("Error writing to log file");
        exit(1);
    }
}

void log_message(char *message) {
    char *event_type = "MESSAGE";
    char *event_data = message;
    int fd = create_log_file();
    log_event(fd, event_type, event_data);
    close(fd);
    printf("Logged message: %s\n", message);
}

void log_warning(char *warning) {
    char *event_type = "WARNING";
    char *event_data = warning;
    int fd = create_log_file();
    log_event(fd, event_type, event_data);
    close(fd);
    printf("Logged warning: %s\n", warning);
}

void log_error(char *error) {
    char *event_type = "ERROR";
    char *event_data = error;
    int fd = create_log_file();
    log_event(fd, event_type, event_data);
    close(fd);
    fprintf(stderr, "Logged error: %s\n", error);
}

int main() {
    char *message = "The sun rises in the east.";
    char *warning = "Disk space is low.";
    char *error = "System crash detected.";

    log_message(message);
    log_warning(warning);
    log_error(error);

    return 0;
}