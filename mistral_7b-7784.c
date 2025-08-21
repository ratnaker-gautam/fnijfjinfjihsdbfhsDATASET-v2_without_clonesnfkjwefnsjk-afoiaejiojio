//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define LOG_FILE "event_logger.log"

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_SIZE];
} LogEntry;

void log_message(const char *message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Failed to open log file: %s\n", LOG_FILE);
        return;
    }

    time_t current_time = time(NULL);
    LogEntry entry = {current_time, ""};
    strftime(entry.message, MAX_LOG_SIZE, "%Y-%m-%d %H:%M:%S ", localtime(&current_time));
    strcat(entry.message, message);

    fwrite(&entry, sizeof(LogEntry), 1, log_file);
    fclose(log_file);
}

int main() {
    puts("Event Logger initialized.");

    // Example usage
    log_message("System started.");
    log_message("User logged in: john_doe.");
    log_message("Temperature sensor reading: 25.5 degrees Celsius.");
    log_message("Hard disk usage: 80%.");

    // Continuously log events in a loop
    while (1) {
        int random_number = rand() % 10;
        if (random_number > 5) {
            char event_message[100];
            snprintf(event_message, sizeof(event_message), "Random number: %d.", random_number);
            log_message(event_message);
        }
        sleep(5);
    }

    return 0;
}