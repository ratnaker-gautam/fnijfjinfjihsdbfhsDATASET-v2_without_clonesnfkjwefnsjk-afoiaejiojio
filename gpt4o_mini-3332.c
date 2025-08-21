//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

// Define maximum length for event messages
#define MAX_EVENT_LENGTH 256

// Function to get the current timestamp
char* current_timestamp() {
    time_t now = time(NULL);
    return ctime(&now);  // ctime returns a string with the current time
}

// Function to log user events
void log_event(const char* event_message) {
    FILE *log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(log_file, "[%s] %s\n", current_timestamp(), event_message);
    fclose(log_file);
}

// Function to simulate user inputs and log them
void user_input_simulator() {
    char event[MAX_EVENT_LENGTH];
    while (1) {
        printf("🌟 Enter an event message (or type 'exit' to stop): ");
        fgets(event, MAX_EVENT_LENGTH, stdin);
        event[strcspn(event, "\n")] = 0; // Remove newline character from input
        if (strcmp(event, "exit") == 0) {
            printf("🛑 Exiting event logging. Goodbye! 🌈\n");
            break;
        }
        log_event(event);
        printf("🎉 Event logged: '%s'\n", event);
    }
}

// Function to display the log file
void display_log() {
    FILE *log_file = fopen("event_log.txt", "r");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }
    char line[MAX_EVENT_LENGTH];
    printf("\n📜 Event Log:\n");
    while (fgets(line, sizeof(line), log_file) != NULL) {
        printf("%s", line);
    }
    fclose(log_file);
}

int main() {
    printf("🌞 Welcome to the Happy Event Logger! 🌈\n");
    printf("🎈 Let’s track your activities in a joyful way!\n");
    
    // Simulate user activities
    user_input_simulator();

    // Display the log contents
    display_log();

    return 0;
}