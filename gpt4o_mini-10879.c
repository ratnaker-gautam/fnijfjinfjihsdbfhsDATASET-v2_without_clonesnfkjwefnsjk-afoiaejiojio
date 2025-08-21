//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define maximum lengths for log entries
#define MAX_LOG_LENGTH 512
#define MAX_TIMESTAMP_LENGTH 30

// Function declarations
void log_event(const char *event);
void analyze_logs(const char *filename);
void display_log_info(const char *log_entry, const char *timestamp);
void simulate_paranoia(const char *message);

// Entry point of the program
int main() {
    const char *log_file = "system.log";

    // Log some events
    log_event("System Start");
    log_event("User Login Attempt - Success");
    log_event("File Accessed - /etc/passwd");
    log_event("User Logout");
    
    // Simulating paranoia
    simulate_paranoia("Log Data Analyzed. Reviewing for anomalies...");

    // Analyze logs
    analyze_logs(log_file);

    // Display conclusion
    simulate_paranoia("Analysis Complete. Closing program.");
    
    return 0;
}

// Function to log an event with current timestamp
void log_event(const char *event) {
    FILE *file = fopen("system.log", "a");
    if (!file) {
        simulate_paranoia("Critical Error: Unable to open log file!");
        exit(EXIT_FAILURE);
    }

    time_t now = time(NULL);
    char timestamp[MAX_TIMESTAMP_LENGTH];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

    fprintf(file, "[%s] %s\n", timestamp, event);
    fclose(file);
}

// Function to analyze logs and search for suspicious activities
void analyze_logs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        simulate_paranoia("Critical Error: Unable to open the logs for analysis!");
        exit(EXIT_FAILURE);
    }

    char log_entry[MAX_LOG_LENGTH];
    while (fgets(log_entry, sizeof(log_entry), file)) {
        char *timestamp = strtok(log_entry, "]");
        if (timestamp) {
            timestamp++;  // Move past ']'
            display_log_info(log_entry, timestamp);
        }
    }
    fclose(file);
}

// Function to display information from the log entry
void display_log_info(const char *log_entry, const char *timestamp) {
    // Check for troubling patterns
    if (strstr(log_entry, "Failed Login") || strstr(log_entry, "Access Denied")) {
        simulate_paranoia("WARNING: Suspicious activity detected!");
        printf("Suspicious entry found: %s", log_entry);
    } else {
        printf("Entry logged: %s", log_entry);
    }
}

// Function to simulate a paranoid reaction
void simulate_paranoia(const char *message) {
    printf("NOTICE: %s\n", message);
    printf("Checking all systems, ensure nothing is amiss...\n");
    for (int i = 0; i < 3; i++) {
        printf("Scan in progress...\n");
        sleep(1);  // Simulating a short delay to mimic scanning
    }
}