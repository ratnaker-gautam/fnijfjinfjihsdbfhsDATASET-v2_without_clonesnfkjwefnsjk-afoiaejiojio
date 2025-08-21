//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define event levels
typedef enum {
    INFO,
    WARNING,
    ERROR
} EventLevel;

// Function to get the current time as a formatted string
const char* get_current_time() {
    static char buffer[20];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return buffer;
}

// Function to log an event to a specified file
void log_event(const char *filename, EventLevel level, const char *message) {
    FILE *file = fopen(filename, "a");  // Open file in append mode
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }

    const char *level_str;
    switch (level) {
        case INFO:
            level_str = "INFO";
            break;
        case WARNING:
            level_str = "WARNING";
            break;
        case ERROR:
            level_str = "ERROR";
            break;
        default:
            level_str = "UNKNOWN";
    }

    fprintf(file, "[%s] [%s] %s\n", get_current_time(), level_str, message);
    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    const char *log_filename = "system_events.log";
    char user_input[256];

    printf("System Event Logger\n");
    printf("Type 'exit' to quit the program.\n");
    
    while(1) {
        printf("Enter event message (INFO/WARNING/ERROR): ");
        fgets(user_input, sizeof(user_input), stdin);
        user_input[strcspn(user_input, "\n")] = 0;  // Remove newline character

        if (strcmp(user_input, "exit") == 0) {
            break;
        }

        EventLevel level;
        if (strncmp(user_input, "INFO:", 5) == 0) {
            level = INFO;
        } else if (strncmp(user_input, "WARNING:", 8) == 0) {
            level = WARNING;
        } else if (strncmp(user_input, "ERROR:", 6) == 0) {
            level = ERROR;
        } else {
            printf("Invalid input. Please start your message with INFO:, WARNING:, or ERROR:.\n");
            continue;
        }

        const char *message = user_input + ((level == INFO) ? 5 : (level == WARNING) ? 8 : 6);
        log_event(log_filename, level, message);
        printf("Event logged: [%s] %s\n", user_input, message);
    }

    printf("Exiting the logger. Goodbye!\n");
    return 0;
}