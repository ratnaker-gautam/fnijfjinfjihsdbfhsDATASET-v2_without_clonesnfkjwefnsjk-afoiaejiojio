//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>

#define MAX_LOG_SIZE 1024
#define LOG_FILE_NAME "event_logger.log"

typedef struct {
    time_t timestamp;
    int event_id;
    char message[MAX_LOG_SIZE];
} LogEntry;

void create_log_file() {
    int file_fd = open(LOG_FILE_NAME, O_WRONLY | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (file_fd == -1) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    close(file_fd);
}

void log_event(int event_id, const char *message) {
    struct tm *timeinfo;
    char time_buffer[80];
    int file_fd;
    size_t len = strlen(message) + 1;
    LogEntry entry;

    time(&entry.timestamp);
    timeinfo = localtime(&entry.timestamp);
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", timeinfo);

    entry.event_id = event_id;
    strcpy(entry.message, message);

    file_fd = open(LOG_FILE_NAME, O_WRONLY | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (write(file_fd, &entry, sizeof(LogEntry)) < 0) {
        perror("Error writing to log file");
        exit(EXIT_FAILURE);
    }
    close(file_fd);

    printf("Logged event: %d - %s\n", event_id, message);
}

int main() {
    create_log_file();

    log_event(1, "User logged in successfully");
    log_event(2, "Temperature sensor reading: 25.5 degrees Celsius");
    log_event(3, "Low disk space warning: 5% free space left");

    return EXIT_SUCCESS;
}