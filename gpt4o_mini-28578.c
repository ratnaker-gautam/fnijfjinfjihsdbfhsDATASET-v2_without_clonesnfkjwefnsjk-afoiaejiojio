//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define BUFFER_SIZE 256
#define LOG_FILE "application.log"
#define ALERT_FILE "alerts.log"

// Function to log alerts
void log_alert(const char *alert) {
    FILE *alert_file = fopen(ALERT_FILE, "a");
    if (alert_file == NULL) {
        perror("Error opening alert file");
        return;
    }
    fprintf(alert_file, "%s: %s\n", __TIME__, alert);
    fclose(alert_file);
}

// Function to check for suspicious activities
void check_for_intrusions(const char *log_entry) {
    // Simple rule: looking for specific keywords
    const char *suspicious_keywords[] = {
        "failed login",
        "root access",
        "unauthorized",
        "reboot",
        "shutdown",
        "malware"
    };
    
    for (int i = 0; i < sizeof(suspicious_keywords) / sizeof(suspicious_keywords[0]); i++) {
        if (strstr(log_entry, suspicious_keywords[i]) != NULL) {
            char alert_message[BUFFER_SIZE];
            snprintf(alert_message, BUFFER_SIZE, "Alert! Suspicious activity detected: \"%s\"", log_entry);
            log_alert(alert_message);
            printf("%s\n", alert_message);  // Print alert to the console
            return;
        }
    }
}

// Function to monitor the log file
void monitor_log_file() {
    char buffer[BUFFER_SIZE];
    FILE *log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    // Move to the end of the file
    fseek(log_file, 0, SEEK_END);

    while (1) {
        // Read new log entries
        while (fgets(buffer, BUFFER_SIZE, log_file) != NULL) {
            // Check for possible intrusion in the log entry
            check_for_intrusions(buffer);
        }
        fflush(log_file);  // Flush the output buffer
        sleep(2);  // Wait for 2 seconds before checking the log again
        clearerr(log_file);  // Clear any errors for the next read
    }

    fclose(log_file);
}

int main() {
    printf("Starting Intrusion Detection System...\n");
    monitor_log_file();
    return 0;
}