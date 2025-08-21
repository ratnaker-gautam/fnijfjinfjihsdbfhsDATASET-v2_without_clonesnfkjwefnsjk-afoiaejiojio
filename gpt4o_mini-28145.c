//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256

// Define colors for terminal output
#define COLOR_RESET "\033[0m"
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN "\033[36m"

// Enum for log levels
typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

// Function to get the current time as a string
const char* get_current_time() {
    static char time_string[20];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", tm_info);
    return time_string;
}

// Function to convert LogLevel to a string
const char* log_level_to_string(LogLevel level) {
    switch (level) {
        case INFO: return COLOR_GREEN "INFO" COLOR_RESET;
        case WARNING: return COLOR_YELLOW "WARNING" COLOR_RESET;
        case ERROR: return COLOR_RED "ERROR" COLOR_RESET;
        default: return "UNKNOWN";
    }
}

// Function to log an event to the console and file
void log_event(LogLevel level, const char *event_message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }

    const char *time_string = get_current_time();
    fprintf(file, "[%s] [%s]: %s\n", time_string, log_level_to_string(level), event_message);
    fclose(file);

    printf("[%s] [%s]: %s\n", time_string, log_level_to_string(level), event_message);
}

// Function to simulate system events
void simulate_events() {
    log_event(INFO, "System boot initiated.");
    
    sleep(1);
    log_event(INFO, "Loading configuration files...");

    sleep(2);
    log_event(WARNING, "Configuration file missing. Using defaults.");

    sleep(1);
    log_event(INFO, "Starting main services...");

    sleep(1);
    log_event(ERROR, "Failed to start service A.");
    
    sleep(2);
    log_event(INFO, "Service B started successfully.");
    
    sleep(1);
    log_event(INFO, "User logged in.");
    
    sleep(1);
    log_event(WARNING, "User attempted to access unauthorized area.");
    
    sleep(1);
    log_event(INFO, "User logged out.");
    
    sleep(1);
    log_event(INFO, "System shutting down...");
}

int main() {
    printf(COLOR_CYAN "Event Logger Starting...\n" COLOR_RESET);
    log_event(INFO, "Logger initiated.");
    
    simulate_events();
    
    log_event(INFO, "Event logging completed.");
    printf(COLOR_CYAN "Event Logger Finished.\n" COLOR_RESET);
    
    return 0;
}