//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "cosmic_events.log"
#define MAX_EVENT_LENGTH 256

void current_time(char* buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void log_event(const char* event) {
    char timestamp[20];
    current_time(timestamp, sizeof(timestamp));

    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening log file!\n");
        return;
    }

    fprintf(log_file, "[%s] %s\n", timestamp, event);
    fclose(log_file);
}

void display_logs() {
    char buffer[BUFSIZ];
    FILE* log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening log file for reading!\n");
        return;
    }

    printf("\n=== Cosmic Event Logs ===\n");
    while (fgets(buffer, sizeof(buffer), log_file)) {
        printf("%s", buffer);
    }
    fclose(log_file);
    printf("==========================\n");
}

void capture_event(const char* event) {
    printf("Capturing event: %s\n", event);
    log_event(event);
}

void create_event(const char* description) {
    char event[MAX_EVENT_LENGTH];
    snprintf(event, sizeof(event), "A cosmic event occurred: %s", description);
    capture_event(event);
}

int main() {
    char user_input[100];

    // Initialize log file
    log_event("Galaxy Control System initialized. Ready to capture cosmic events.");

    while (1) {
        printf("Enter a cosmic event description (or 'exit' to quit): ");
        fgets(user_input, sizeof(user_input), stdin);
        
        // Remove newline character from the input
        user_input[strcspn(user_input, "\n")] = 0;

        if (strcmp(user_input, "exit") == 0) {
            break;
        } else if (strcmp(user_input, "show logs") == 0) {
            display_logs();
        } else {
            create_event(user_input);
        }
    }
    
    log_event("Galaxy Control System terminated.");
    return 0;
}