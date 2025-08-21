//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define LOG_FILE "intrusion_log.txt"
#define MAX_BUF 1024
#define THRESHOLD 5 // Threshold for alerts
#define ALERT_DELAY 10 // Delay between alerts in seconds

typedef struct {
    char timestamp[20];
    char event[MAX_BUF];
} LogEntry;

LogEntry logs[MAX_BUF];
int log_count = 0;

// Function to handle signals
void signal_handler(int signal) {
    switch(signal) {
        case SIGINT:
            printf("\nShutting down Intrusion Detection System.\n");
            exit(0);
        default:
            break;
    }
}

// Function to log events
void log_event(const char *event) {
    if (log_count < MAX_BUF) {
        time_t now = time(NULL);
        strftime(logs[log_count].timestamp, sizeof(logs[log_count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        strncpy(logs[log_count].event, event, MAX_BUF);
        log_count++;
        printf("[LOG] %s: %s\n", logs[log_count - 1].timestamp, event);
    } else {
        printf("[LOG LIMIT REACHED] Cannot log more events.\n");
    }
}

// Function to simulate intrusion detection
void detect_intrusion() {
    char command[MAX_BUF];
    FILE *fp;
    
    // Check for failed login attempts
    if ((fp = fopen("/var/log/auth.log", "r")) == NULL) {
        perror("Failed to open log file");
        return;
    }

    int failed_logins = 0;
    while (fgets(command, sizeof(command), fp) != NULL) {
        if (strstr(command, "Failed password") != NULL) {
            failed_logins++;
            if (failed_logins > THRESHOLD) {
                log_event("ALERT: Multiple failed login attempts detected.");
                sleep(ALERT_DELAY);
            }
        }
    }
    
    fclose(fp);
}

// Function to create a log file
void create_log_file() {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }
    fclose(fp);
}

// Function to display logs
void display_logs() {
    FILE *fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        perror("Unable to read log file");
        return;
    }
    char buffer[MAX_BUF];
    printf("Intrusion Detection Logs:\n");
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
    fclose(fp);
}

// Main function
int main() {
    signal(SIGINT, signal_handler);
    
    create_log_file();
    
    while (1) {
        printf("Running intrusion detection...\n");
        detect_intrusion();
        sleep(5); // Polling interval
    }

    return 0;
}