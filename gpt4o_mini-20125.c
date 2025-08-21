//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256

void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    time_t now = time(NULL);
    struct tm *tm_info;
    char buffer[26];
    
    tm_info = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(file, "[%s] %s\n", buffer, event);
    fclose(file);
}

void init_system() {
    log_event("System booting up...");
}

void shutdown_system() {
    log_event("System is shutting down...");
}

void user_action(const char *action) {
    char event[MAX_EVENT_LENGTH];
    snprintf(event, sizeof(event), "User action: %s", action);
    log_event(event);
}

void simulate_user_actions() {
    user_action("Logged in");
    user_action("Opened a file");
    user_action("Edited a file");
    user_action("Saved a file");
    user_action("Logged out");
}

void print_usage() {
    fprintf(stderr, "Usage: event_logger\n");
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        print_usage();
        return EXIT_FAILURE;
    }

    init_system();
    
    simulate_user_actions();
    
    shutdown_system();

    return EXIT_SUCCESS;
}