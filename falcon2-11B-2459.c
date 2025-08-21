//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: automated
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// Define a structure to hold log information
struct LogEntry {
    int pid;
    char message[256];
};

// Function to log an event
void log_event(int pid, char* message) {
    struct LogEntry entry;
    entry.pid = pid;
    strncpy(entry.message, message, sizeof(entry.message));

    // Open a file to write the log
    FILE* file = fopen("log.txt", "a");
    if (file == NULL) {
        printf("Error: Failed to open log file\n");
        return;
    }

    // Write the log entry to the file
    fprintf(file, "%d: %s\n", pid, entry.message);

    // Close the file
    fclose(file);
}

int main() {
    // Get the current time
    time_t now = time(NULL);

    // Generate a random PID
    int pid = rand() % 1000;

    // Generate a random message
    char* message = "This is a test message";

    // Log the event
    log_event(pid, message);

    // Print the log entry
    printf("Logged event: PID=%d, Message=%s\n", pid, message);

    // Sleep for 5 seconds
    sleep(5);

    return 0;
}