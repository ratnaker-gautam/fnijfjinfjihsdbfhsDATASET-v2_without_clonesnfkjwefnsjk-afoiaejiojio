//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "system_events.log"
#define MAX_EVENT_DESC 256
#define MAX_COMMAND_LENGTH 512

void log_event(const char* event_desc) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    // Get current time
    time_t rawtime;
    struct tm* timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);

    // Format timestamp
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);

    // Write to log file
    fprintf(log_file, "[%s] %s\n", timestamp, event_desc);
    fclose(log_file);
}

void execute_command(const char* command) {
    int ret = system(command);
    if (ret == -1) {
        perror("Failed to execute command");
        log_event("Failed to execute command");
    } else {
        char log_message[MAX_EVENT_DESC] = "Executed command: ";
        strncat(log_message, command, sizeof(log_message) - strlen(log_message) - 1);
        log_event(log_message);
    }
}

void show_help() {
    printf("System Event Logger\n");
    printf("Commands:\n");
    printf("  record <event>  - Record a custom event\n");
    printf("  run <command>   - Execute a system command\n");
    printf("  view            - View the event log\n");
    printf("  help            - Show help\n");
    printf("  exit            - Exit the program\n");
}

void view_log() {
    FILE* log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }

    char line[512];
    while (fgets(line, sizeof(line), log_file)) {
        printf("%s", line);
    }
    fclose(log_file);
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char command[MAX_EVENT_DESC];

    printf("Welcome to the System Event Logger!\n");
    show_help();

    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            continue;
        }

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strncmp(input, "record ", 7) == 0) {
            const char* event_desc = input + 7;
            log_event(event_desc);
            printf("Event recorded: %s\n", event_desc);
        } else if (strncmp(input, "run ", 4) == 0) {
            const char* command_to_run = input + 4;
            execute_command(command_to_run);
        } else if (strcmp(input, "view") == 0) {
            view_log();
        } else if (strcmp(input, "help") == 0) {
            show_help();
        } else if (strcmp(input, "exit") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for a list of commands.\n");
        }
    }

    return 0;
}