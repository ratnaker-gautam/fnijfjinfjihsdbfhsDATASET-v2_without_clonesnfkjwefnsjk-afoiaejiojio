//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <signal.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LOGS 100
#define BUFFER_SIZE 1024
#define SAFE_THRESHOLD 5

typedef struct {
    char command[BUFFER_SIZE];
    time_t timestamp;
} LogEntry;

LogEntry logs[MAX_LOGS];
int log_count = 0;

void log_command(const char* command) {
    if (log_count < MAX_LOGS) {
        strcpy(logs[log_count].command, command);
        logs[log_count].timestamp = time(NULL);
        log_count++;
    } else {
        printf("Log is full, cannot log more commands!\n");
    }
}

void display_logs() {
    printf("\n--- Command Logs ---\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%ld] %s\n", logs[i].timestamp, logs[i].command);
    }
}

void suspicious_activity_check() {
    // Simple check based on log count
    if (log_count > SAFE_THRESHOLD) {
        printf("\n! WARNING: Potential Intrusion Detected !\n");
        display_logs();
    } else {
        printf("System secure, no suspicious activity found.\n");
    }
}

bool validate_command(const char* command) {
    // Simplified command validation logic
    // (In practice, use a more sophisticated approach)
    if (strstr(command, "rm -rf") || strstr(command, "curl") || strstr(command, "wget")) {
        printf("Warning: Suspicious command detected: %s\n", command);
        return false;
    }
    return true;
}

void execute_command(const char* command) {
    if (validate_command(command)) {
        system(command);
        log_command(command);
    } else {
        printf("Command blocked for security reasons.\n");
    }
}

void signal_handler(int signum) {
    printf("\nProgram is shutting down safely.\n");
    display_logs();
    exit(signum);
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    char command[BUFFER_SIZE];

    printf("Intrusion Detection Demo\n");
    printf("=========================\n");

    while (true) {
        printf("Enter command to execute or type 'exit' to quit: ");
        fgets(command, BUFFER_SIZE, stdin);
        
        // Remove trailing newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the program.\n");
            break;
        }

        execute_command(command);
        suspicious_activity_check();
    }

    return 0;
}