//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_DESC_LENGTH 256
#define LOG_FILE "apocalypse_log.txt"

typedef struct {
    time_t timestamp;
    char description[EVENT_DESC_LENGTH];
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char *description) {
    if (event_count < MAX_EVENTS) {
        events[event_count].timestamp = time(NULL);
        strncpy(events[event_count].description, description, EVENT_DESC_LENGTH - 1);
        events[event_count].description[EVENT_DESC_LENGTH - 1] = '\0'; // Ensure null termination
        event_count++;
        printf("Event logged: %s\n", description);
    } else {
        printf("Event log is full, cannot log more events!\n");
    }
}

void save_log() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing!\n");
        return;
    }
    
    for (int i = 0; i < event_count; i++) {
        char time_buffer[30];
        struct tm *tm_info;
        tm_info = localtime(&events[i].timestamp);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] %s\n", time_buffer, events[i].description);
    }
    
    fclose(file);
    event_count = 0; // Reset event count after saving
}

void print_log() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for reading!\n");
        return;
    }
    
    char line[EVENT_DESC_LENGTH + 30];
    printf("=== Apocalypse Log ===\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

void display_help() {
    printf("=== Help Menu ===\n");
    printf("Commands:\n");
    printf("  log <description> - Log an event\n");
    printf("  save - Save events to log file\n");
    printf("  print - Print the log file\n");
    printf("  exit - Exit the program\n");
}

int main() {
    char command[EVENT_DESC_LENGTH];

    printf("Welcome to the Apocalypse Event Logger!\n");
    display_help();

    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break; // Exit on EOF
        }

        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "log ", 4) == 0) {
            log_event(command + 4); // Get the event description
        } else if (strcmp(command, "save") == 0) {
            save_log();
            printf("Events saved to log file.\n");
        } else if (strcmp(command, "print") == 0) {
            print_log();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Apocalypse Event Logger. Stay alive!\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
            display_help();
        }
    }

    return 0;
}