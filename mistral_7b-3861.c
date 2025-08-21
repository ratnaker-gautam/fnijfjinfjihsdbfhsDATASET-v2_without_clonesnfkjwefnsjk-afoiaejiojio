//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define LOG_FILE "event.log"
#define MAX_LINE_LENGTH 1024
#define LOG_PERMISSIONS 0644

typedef struct {
    time_t timestamp;
    int pid;
    char message[MAX_LINE_LENGTH];
} LogEntry;

void log_message(int pid, const char* message) {
    LogEntry entry;
    time_t current_time;

    current_time = time(NULL);
    entry.timestamp = current_time;
    entry.pid = pid;
    strncpy(entry.message, message, MAX_LINE_LENGTH - 1);

    int log_file_descriptor = open(LOG_FILE, O_WRONLY | O_APPEND | O_CREAT, LOG_PERMISSIONS);
    if (log_file_descriptor < 0) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    char timestamp_string[20];
    strftime(timestamp_string, sizeof(timestamp_string), "%Y-%m-%d %H:%M:%S", localtime(&entry.timestamp));

    char log_entry_string[MAX_LINE_LENGTH];
    snprintf(log_entry_string, sizeof(log_entry_string), "%s [PID:%d] %s\n", timestamp_string, entry.pid, entry.message);

    write(log_file_descriptor, log_entry_string, strlen(log_entry_string));

    close(log_file_descriptor);
}

int main(void) {
    int pid = getpid();

    char* greeting_message = "Hello, I'm process %d starting up.";
    log_message(pid, greeting_message);

    // Perform some computationally intensive task here
    for (int i = 0; i < 1000000; i++) {
        // Some heavy computation
    }

    char* completion_message = "Process %d has completed its task.";
    log_message(pid, completion_message);

    return EXIT_SUCCESS;
}