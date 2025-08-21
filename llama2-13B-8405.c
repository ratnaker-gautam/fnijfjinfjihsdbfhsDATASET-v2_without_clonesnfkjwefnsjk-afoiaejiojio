//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENT_SIZE 1024
#define MAX_LOG_FILES 10
#define LOG_LEVEL_DEBUG 1
#define LOG_LEVEL_INFO 2
#define LOG_LEVEL_WARNING 3
#define LOG_LEVEL_ERROR 4

typedef enum {
    LEVEL_DEBUG,
    LEVEL_INFO,
    LEVEL_WARNING,
    LEVEL_ERROR
} LogLevel;

struct LogEvent {
    time_t timestamp;
    LogLevel level;
    char message[MAX_EVENT_SIZE];
};

static int log_fd = -1;
static char log_file[256];
static int log_rotate = 0;

void init_log(const char *log_file_name) {
    if (log_fd != -1) {
        close(log_fd);
    }

    log_fd = open(log_file_name, O_RDWR | O_CREAT, 0644);
    if (log_fd == -1) {
        perror("Error opening log file");
        exit(1);
    }

    log_rotate = 0;
}

void log_event(LogLevel level, const char *message) {
    struct LogEvent event;
    event.timestamp = time(NULL);
    event.level = level;
    strncpy(event.message, message, MAX_EVENT_SIZE);

    if (log_rotate) {
        rotate_log();
    }

    if (write(log_fd, &event, sizeof(event)) == -1) {
        perror("Error writing to log file");
    }
}

void rotate_log() {
    char new_log_file[256];
    int new_log_fd;

    // Create a new log file with the same name as the current one, but with a different extension
    strcpy(new_log_file, log_file);
    strcat(new_log_file, ".old");

    // Close the current log file and open the new one
    close(log_fd);
    new_log_fd = open(new_log_file, O_RDWR | O_CREAT, 0644);
    if (new_log_fd == -1) {
        perror("Error opening new log file");
    }

    // Renumber the log files
    int i = 1;
    while (i <= MAX_LOG_FILES) {
        if (log_file[i-1] != '\0') {
            break;
        }
        i++;
    }

    // Move the old log files to the archive directory
    char archive_dir[256];
    strcpy(archive_dir, "/var/log/");
    strcat(archive_dir, log_file);
    rename(log_file, archive_dir);

    // Update the log file name
    strcpy(log_file, new_log_file);
    log_rotate = 1;
}

int main() {
    init_log("event.log");

    log_event(LEVEL_DEBUG, "Starting program");
    log_event(LEVEL_INFO, "Hello, world!");
    log_event(LEVEL_WARNING, "This is a warning");
    log_event(LEVEL_ERROR, "This is an error");

    return 0;
}