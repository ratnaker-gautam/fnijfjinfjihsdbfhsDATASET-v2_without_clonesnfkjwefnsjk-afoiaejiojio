//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define LOG_FILE "/tmp/my_logger.log"

// Paranoid check: Check if the log file exists and is writable
void check_log_file() {
    struct stat st;
    if (stat(LOG_FILE, &st) != 0 || !(S_ISREG(st.st_mode) && S_IWUSR & st.st_mode)) {
        perror("Error creating or writing to log file");
        exit(EXIT_FAILURE);
    }
}

// Paranoid check: Check if the message length is valid
void check_message_length(const char *message) {
    size_t message_len = strlen(message);
    if (message_len > MAX_EVENT_SIZE) {
        fprintf(stderr, "Error: Message length exceeds maximum allowed size\n");
        exit(EXIT_FAILURE);
    }
}

// Paranoid check: Open the log file in append mode
int open_log_file() {
    int fd = open(LOG_FILE, O_WRONLY | O_APPEND | O_CREAT, 0600);
    if (fd < 0) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    return fd;
}

// Paranoid event logger function
void log_event(const char *event_type, const char *message) {
    check_log_file();
    check_message_length(message);

    int fd = open_log_file();
    time_t current_time = time(NULL);
    char time_string[256];
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", localtime(&current_time));

    char event_line[MAX_EVENT_SIZE];
    snprintf(event_line, sizeof(event_line), "%s [%s] %s\n", time_string, event_type, message);

    if (write(fd, event_line, strlen(event_line)) != strlen(event_line)) {
        perror("Error writing to log file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    close(fd);
}

// Paranoid usage example
int main() {
    log_event("INFO", "Application started");
    log_event("WARNING", "Temperature sensor error: 50 degrees Celsius");
    log_event("ERROR", "Database connection failed");
    return EXIT_SUCCESS;
}