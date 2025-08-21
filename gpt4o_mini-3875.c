//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "events.log"
#define BUFFER_SIZE 256

// Enum for log levels
typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

// Function to get current time as a formatted string
char* get_current_time() {
    time_t raw_time;
    struct tm *time_info;
    char *buffer = malloc(20);

    time(&raw_time);
    time_info = localtime(&raw_time);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", time_info);
    
    return buffer;
}

// Function to log an event to the log file
void log_event(LogLevel level, const char *message) {
    FILE *file;
    const char *level_strings[] = { "INFO", "WARNING", "ERROR" };
    
    // Open the log file in append mode
    file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        return;
    }

    // Get current time
    char *current_time = get_current_time();
    
    // Write log entry to file
    fprintf(file, "[%s] [%s]: %s\n", current_time, level_strings[level], message);
    
    // Clean up
    free(current_time);
    fclose(file);
}

// Function to simulate user login and log the event
void user_login(const char *username) {
    char log_message[BUFFER_SIZE];
    
    // Create a log message for user login
    snprintf(log_message, BUFFER_SIZE, "User %s logged in", username);
    log_event(INFO, log_message);
}

// Function to simulate an error and log it
void simulate_error(const char *username) {
    char log_message[BUFFER_SIZE];
    
    // Create a log message for error
    snprintf(log_message, BUFFER_SIZE, "Failed login attempt for user %s", username);
    log_event(ERROR, log_message);
}

// Function to simulate a warning event
void warning_event(const char *username) {
    char log_message[BUFFER_SIZE];
    
    // Create a log message for warning
    snprintf(log_message, BUFFER_SIZE, "User %s has been inactive for a long period", username);
    log_event(WARNING, log_message);
}

// Function to display the log entries in console
void display_logs() {
    char line[BUFFER_SIZE];
    FILE *file = fopen(LOG_FILE, "r");

    if (file == NULL) {
        perror("Unable to read log file");
        return;
    }

    printf("Event Log:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
}

int main() {
    // Initialize the system
    printf("Event Logger System Started\n");

    // Simulating user activity
    user_login("Alice");
    user_login("Bob");
    simulate_error("Bob");
    warning_event("Alice");
    user_login("Charlie");
    
    // Display the logs
    display_logs();

    printf("Logging complete. Check 'events.log' for details.\n");

    return 0;
}