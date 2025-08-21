//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_ENTRIES 100
#define LOG_ENTRY_SIZE 256

// Log Structure Definition
typedef struct {
    char timestamp[20];
    char ip_address[16];
    char action[50];
} LogEntry;

// Singleton for logs
LogEntry logs[MAX_LOG_ENTRIES];
int log_count = 0;

// Function to get the current timestamp
void get_timestamp(char* buffer) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Function to add a log entry
void add_log(const char* ip_address, const char* action) {
    if (log_count < MAX_LOG_ENTRIES) {
        get_timestamp(logs[log_count].timestamp);
        strncpy(logs[log_count].ip_address, ip_address, 15);
        strncpy(logs[log_count].action, action, 49);
        log_count++;
    } else {
        printf("Log capacity reached. Consider clearing logs.\n");
    }
}

// Function to display logs
void display_logs() {
    printf("\n--- Intrusion Detection System Logs ---\n");
    for (int i = 0; i < log_count; i++) {
        printf("%s | IP: %s | Action: %s\n", 
               logs[i].timestamp, 
               logs[i].ip_address, 
               logs[i].action);
    }
}

// Function to simulate suspicious activity detection
void simulate_activity(const char* ip_address) {
    // Simple condition to detect "suspicious" activity
    if (strcmp(ip_address, "192.168.1.102") == 0) {
        add_log(ip_address, "Detected suspicious activity");
        printf("Alert! Suspicious activity detected from IP: %s\n", ip_address);
    } else {
        add_log(ip_address, "Normal activity");
    }
}

int main() {
    // Simulate monitoring network activities
    char* test_ips[] = {
        "192.168.1.100",
        "192.168.1.101",
        "192.168.1.102", // Suspicious IP for demonstration
        "192.168.1.103",
        "192.168.1.104"
    };

    printf("Starting Intrusion Detection System...\n");
    for (int i = 0; i < 5; i++) {
        printf("Monitoring IP: %s...\n", test_ips[i]);
        simulate_activity(test_ips[i]);
        sleep(1); // Wait 1 second before next simulation
    }

    // Display final logs
    display_logs();
    return 0;
}