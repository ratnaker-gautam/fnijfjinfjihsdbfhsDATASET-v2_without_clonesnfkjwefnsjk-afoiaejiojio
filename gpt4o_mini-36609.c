//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <syslog.h>

#define MAX_LOG_MSG_LENGTH 256
#define LOG_FILE "event_logger.log"
#define LOG_LEVEL_INFO "INFO"
#define LOG_LEVEL_ERROR "ERROR"
#define LOG_LEVEL_DEBUG "DEBUG"

void write_log(const char *level, const char *message) {
    FILE *logfile;
    time_t now;
    char time_str[100];

    // Open log file for appending
    logfile = fopen(LOG_FILE, "a");
    if (logfile == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    // Get current time
    time(&now);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&now));

    // Write the log message
    fprintf(logfile, "[%s] [%s]: %s\n", time_str, level, message);
    fclose(logfile);
}

void log_event(const char *event) {
    write_log(LOG_LEVEL_INFO, event);
}

void log_error(const char *error_msg) {
    write_log(LOG_LEVEL_ERROR, error_msg);
}

void log_debug(const char *debug_msg) {
    write_log(LOG_LEVEL_DEBUG, debug_msg);
}

void simulate_user_activity() {
    const char *activities[] = {
        "User logged in.",
        "User opened settings.",
        "User changed the password.",
        "User logged out.",
        "User accessed report.",
        "User updated profile.",
        "User uploaded a file.",
        "User downloaded a file.",
        "User deleted an account.",
        "User viewed notifications."
    };

    size_t activity_count = sizeof(activities) / sizeof(activities[0]);
    
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int random_index = rand() % activity_count;
        log_event(activities[random_index]);
        sleep(1); // Simulate delay between activities
    }
}

void handle_error(const char *error) {
    // Process the error
    log_error(error);
    
    // Inform the user
    printf("Error occurred: %s\n", error);
}

void environment_init() {
    // Initialize logging by opening the syslog
    openlog("EventLogger", LOG_PID | LOG_CONS, LOG_USER);
    log_debug("Environment initialized and logging begun.");
}

void environment_cleanup() {
    // Clean up logging
    log_debug("Cleaning up the environment and closing syslog.");
    closelog();
}

int main() {
    environment_init();

    log_event("Starting the application...");
    
    // Simulate user actions
    simulate_user_activity();
    
    // Simulate an error for testing
    handle_error("Failed to fetch data from the server.");

    log_event("Ending the application...");

    environment_cleanup();

    return EXIT_SUCCESS;
}