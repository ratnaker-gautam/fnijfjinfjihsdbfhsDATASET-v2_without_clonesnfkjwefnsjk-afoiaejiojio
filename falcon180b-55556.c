//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ultraprecise
/* This is a unique C System event logger example program in an ultraprecise style */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_FILE_SIZE (10 * 1024 * 1024) // 10MB

// Struct to hold event data
typedef struct {
    time_t timestamp;
    char event_type[32];
    char event_data[1024];
} EventData;

// Function to log an event
void log_event(const char* event_type, const char* event_data) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[64];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    EventData event_data_struct = {
       .timestamp = now,
       .event_type = event_type,
       .event_data = event_data
    };

    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - %s: %s\n", timestamp_str, event_data_struct.event_type, event_data_struct.event_data);

    fclose(log_file);
}

// Function to trim the log file if it exceeds the maximum size
void trim_log_file() {
    FILE* log_file = fopen(LOG_FILE, "r+");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    fseek(log_file, 0, SEEK_END);
    long file_size = ftell(log_file);

    if (file_size > MAX_LOG_FILE_SIZE) {
        long bytes_to_remove = file_size - MAX_LOG_FILE_SIZE;
        fseek(log_file, -bytes_to_remove, SEEK_END);
        ftruncate(fileno(log_file), MAX_LOG_FILE_SIZE);
    }

    fclose(log_file);
}

int main() {
    log_event("Program started", "");

    // Example events
    log_event("Button clicked", "OK button");
    log_event("File saved", "settings.ini");
    log_event("Connection established", "192.168.1.1:80");

    trim_log_file();

    return 0;
}