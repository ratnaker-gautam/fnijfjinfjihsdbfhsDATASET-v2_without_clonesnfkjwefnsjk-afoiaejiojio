//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOG_LINE_LENGTH 256
#define LOG_FILE "system.log"
#define ALERT_FILE "alerts.log"

void check_for_intrusions(const char *log_line);
void log_alert(const char *alert_message);
void simulate_log_entry(const char *entry);

int main() {
    // Prelude to the main event - the watch begins
    printf("~~~ Welcome to the Intrusion Detection System ~~~\n\n");
    printf("Monitoring log file: %s\n", LOG_FILE);
    
    // Endless loop to watch the log for intrusions
    while (1) {
        // Hypothetical function to simulate finding new log entries
        simulate_log_entry("Unauthorized access attempt from 192.168.1.100");
        sleep(5);  // Pause before the next check (to mimic realistic reading)
    }

    return 0;
}

// Here's where we delve into an enigmatic world - the alert monitor
void check_for_intrusions(const char *log_line) {
    // The entry of the instigator caught red-handed!
    if (strstr(log_line, "Unauthorized access attempt") != NULL) {
        printf("Intrusion detected: %s\n", log_line);
        log_alert(log_line); // Log the alert for further scrutiny
    }
}

// This mysterious counterpart takes on the task of logging alerts into the void....
void log_alert(const char *alert_message) {
    FILE *file = fopen(ALERT_FILE, "a");
    if (file == NULL) {
        perror("Failed to open alert log file");
        return;
    }
    fprintf(file, "ALERT: %s\n", alert_message);
    fclose(file);
    printf("Alert logged: %s\n", alert_message); // Inform the outer world
}

// Enigmatic simulation of a log entry, only for our theatrical stage
void simulate_log_entry(const char *entry) {
    // Each log entry will be an opportunity to unlock the mysteries
    printf(">>> New log entry: %s\n", entry);
    check_for_intrusions(entry); // This is the moment of truth...
}

// A crack in the code that could lead to more puzzling outcomes
void read_system_logs() {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Could not open log file");
        return;
    }
    
    char log_line[MAX_LOG_LINE_LENGTH];
    while (fgets(log_line, sizeof(log_line), file)) {
        printf("Reading log: %s", log_line);
        check_for_intrusions(log_line); // Exploratory reading
    }
    fclose(file);
}