//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define LOG_FILE "intrusion_log.txt"
#define MAX_INPUT 1024

typedef struct {
    char command[MAX_INPUT];
    time_t timestamp;
} Event;

void log_event(const char *event_message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(log_file, "%s: %s\n", ctime(&(time_t){time(NULL)}), event_message);
    fclose(log_file);
}

void monitor_command(const char *command) {
    char *restricted_commands[] = {"rm", "chmod", "chown", NULL};
    for(int i = 0; restricted_commands[i] != NULL; i++) {
        if (strstr(command, restricted_commands[i]) == command) {
            log_event("Possible intrusive command detected:");
            log_event(command);
            printf("Alert! Intrusive command attempted: %s\n", command);
            return;
        }
    }
    printf("Command executed: %s\n", command);
}

void display_help() {
    printf("Intrusion Detection System\n");
    printf("Commands:\n");
    printf(" - Type any command to simulate execution\n");
    printf(" - Type 'exit' to quit\n");
    printf(" - Type 'help' for this message\n");
}

int main() {
    char input[MAX_INPUT];

    display_help();

    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Handle EOF
        }
        
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "help") == 0) {
            display_help();
        } else {
            monitor_command(input);
        }
    }

    printf("Exiting Intrusion Detection System.\n");
    return 0;
}