//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define LOG_FILE "intrusion_log.txt"
#define MAX_INPUT_SIZE 1024
#define THRESHOLD 10

typedef struct {
    char command[MAX_INPUT_SIZE];
    time_t timestamp;
} CommandLog;

CommandLog commandLogs[THRESHOLD];
int logIndex = 0;

// Function to log command
void logCommand(const char *command) {
    commandLogs[logIndex].timestamp = time(NULL);
    strncpy(commandLogs[logIndex].command, command, MAX_INPUT_SIZE);
    logIndex = (logIndex + 1) % THRESHOLD;
}

// Function to write log to file
void writeLogToFile() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        exit(1);
    }
    
    for (int i = 0; i < THRESHOLD; i++) {
        if (strlen(commandLogs[i].command) > 0) {
            fprintf(file, "[%s] %s\n", ctime(&commandLogs[i].timestamp), commandLogs[i].command);
        }
    }
    fclose(file);
}

// Simulated command execution
void executeCommand(const char *command) {
    printf("Executing command: %s\n", command);
    logCommand(command);
    // Here you can add actual command execution logic if needed
}

// Function to display the log
void displayLog() {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Failed to open log file");
        exit(1);
    }
    
    char line[MAX_INPUT_SIZE + 32];
    printf("\nIntrusion Log:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

// Function to alert potential intrusion
void checkForIntrusion() {
    // A simple example of checking for too many commands in a short time span
    if (logIndex >= THRESHOLD) {
        printf("Potential intrusion detected! Too many commands executed.\n");
        writeLogToFile();
        
        // Implement alerting mechanism here (e.g., email, notification)
        
        // Reset the log index
        logIndex = 0;
        memset(commandLogs, 0, sizeof(commandLogs));
    }
}

// Main program
int main() {
    char command[MAX_INPUT_SIZE];

    printf("Welcome to the Visionary Intrusion Detection System!\n");
    
    while (1) {
        printf("Enter a command (or type 'exit' to quit, 'log' to view the log): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        } else if (strcmp(command, "log") == 0) {
            displayLog();
            continue;
        }

        executeCommand(command);
        checkForIntrusion();
    }

    // Final write to log before exiting
    writeLogToFile();

    return 0;
}