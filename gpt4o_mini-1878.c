//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h> // For getpid() and sleep()

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 256

// Function to get current time as a string
const char* current_time() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    static char buffer[20];
    strftime(buffer, sizeof(buffer)-1, "%Y-%m-%d %H:%M:%S", t);
    return buffer;
}

// Function to log events to a file
void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "[%s] %s\n", current_time(), event);
    fclose(file);
}

// Function to simulate user login event
void user_login(const char *username) {
    char log[MAX_EVENT_SIZE];
    snprintf(log, sizeof(log), "User '%s' logged in.", username);
    log_event(log);
}

// Function to simulate user logout event
void user_logout(const char *username) {
    char log[MAX_EVENT_SIZE];
    snprintf(log, sizeof(log), "User '%s' logged out.", username);
    log_event(log);
}

// Function to simulate file access event
void file_access(const char *filename) {
    char log[MAX_EVENT_SIZE];
    snprintf(log, sizeof(log), "File '%s' accessed.", filename);
    log_event(log);
}

// Helper function to simulate system events
void simulate_events() {
    user_login("alice");
    sleep(1); // Simulate time delay
    file_access("example.txt");
    sleep(2); // Simulate time delay
    user_logout("alice");

    user_login("bob");
    sleep(1);
    file_access("another_file.txt");
    sleep(2);
    user_logout("bob");
}

// Function to display log file content
void display_log() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Unable to open log file for reading");
        exit(EXIT_FAILURE);
    }

    char line[MAX_EVENT_SIZE];
    printf("\nEvent Log:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    // Initialize the logging system
    printf("Starting the Event Logger...\n");
    // Create or clear the log file
    FILE *file = fopen(LOG_FILE, "w");
    if (file == NULL) {
        perror("Unable to create log file");
        return EXIT_FAILURE;
    }
    fclose(file);

    // Simulate various system events
    simulate_events();

    // Display the logged events
    display_log();

    return EXIT_SUCCESS;
}