//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MESSAGE_MAX_LENGTH 256

void log_event(const char *event_message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }

    // Get the current time
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    // Format time string
    char time_buffer[20];
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    
    // Write to log file
    fprintf(log_file, "[%s] %s\n", time_buffer, event_message);
    fclose(log_file);
}

void perform_file_operations() {
    log_event("File operations started.");

    FILE *file = fopen("sample.txt", "w");
    if (file == NULL) {
        log_event("Failed to open sample.txt for writing.");
        return;
    }

    fprintf(file, "Hello, this is a sample text file!\n");
    log_event("Writing to sample.txt was successful.");

    fclose(file);
    log_event("Closed sample.txt.");
}

void system_event_simulation() {
    log_event("Simulating system events...");
    sleep(1);
    log_event("System event 1 completed.");
    sleep(1);
    log_event("System event 2 completed.");
    sleep(1);
    log_event("System event 3 completed.");
}

int main() {
    log_event("Event logger started.");

    perform_file_operations();
    system_event_simulation();

    log_event("Event logger finished.");
    return 0;
}