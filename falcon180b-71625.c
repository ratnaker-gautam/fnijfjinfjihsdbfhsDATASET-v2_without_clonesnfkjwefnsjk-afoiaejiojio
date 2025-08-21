//Falcon-180B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define MAX_BUFFER_SIZE 1024
#define LOG_FILE_NAME "system_event_log.txt"

static FILE *log_file = NULL;

void open_log_file() {
    log_file = fopen(LOG_FILE_NAME, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Unable to open log file %s\n", LOG_FILE_NAME);
        exit(1);
    }
}

void close_log_file() {
    if (log_file!= NULL) {
        fclose(log_file);
        log_file = NULL;
    }
}

void log_event(const char *event_type, const char *event_message) {
    if (log_file == NULL) {
        open_log_file();
    }

    char buffer[MAX_BUFFER_SIZE];
    time_t current_time = time(NULL);
    struct tm *time_info = localtime(&current_time);
    strftime(buffer, MAX_BUFFER_SIZE, "%Y-%m-%d %H:%M:%S", time_info);

    fprintf(log_file, "%s - %s: %s\n", buffer, event_type, event_message);
}

int main() {
    open_log_file();

    log_event("System startup", "Starting up system");

    // Simulate some system events
    log_event("File created", "Created file /tmp/test.txt");
    log_event("File deleted", "Deleted file /tmp/test.txt");
    log_event("Process started", "Started process with PID 1234");
    log_event("Process terminated", "Terminated process with PID 1234");

    close_log_file();

    return 0;
}