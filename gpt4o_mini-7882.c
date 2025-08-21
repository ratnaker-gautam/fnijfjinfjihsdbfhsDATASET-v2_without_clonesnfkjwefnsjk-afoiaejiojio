//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to get the current timestamp as a string
const char* get_current_time() {
    static char buffer[20];
    time_t rawtime;
    struct tm *timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    return buffer;
}

// Function to log an event to the log file
void log_event(const char* event) {
    FILE *file = fopen("event_log.txt", "a"); // Open file in append mode
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        return;
    }
    fprintf(file, "[%s] %s\n", get_current_time(), event);
    fclose(file);
}

// Main function
int main() {
    char input[256];
    printf("Welcome to the Event Logger!\n");
    printf("Type your events (or type 'exit' to quit):\n");

    while (1) {
        printf("> "); // Prompt user for input
        fgets(input, sizeof(input), stdin); // Read user input

        // Remove newline character from input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Check if user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Event Logger. Thank you!\n");
            break;
        }

        // Log the event
        log_event(input);
        printf("Event logged: %s\n", input);
    }

    return 0;
}