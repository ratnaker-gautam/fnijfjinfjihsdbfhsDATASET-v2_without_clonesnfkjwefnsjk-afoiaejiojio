//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_ENTRIES 1000
#define THRESHOLD 5
#define LOG_FILE "system_log.txt"

// Structure to hold log entry data
typedef struct {
    char timestamp[20];
    char ip_address[16];
    char action[50];
} LogEntry;

// Array to store log entries
LogEntry log_entries[MAX_LOG_ENTRIES];
int log_count = 0;

// Function to get the current timestamp
void get_current_timestamp(char* buffer) {
    time_t now;
    time(&now);
    struct tm* local = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", local);
}

// Function to read logs from file
void read_logs() {
    FILE* file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Failed to open log file");
        return;
    }

    while (fscanf(file, "%19s %15s %49s\n", log_entries[log_count].timestamp,
                  log_entries[log_count].ip_address,
                  log_entries[log_count].action) != EOF) {
        log_count++;
        if (log_count >= MAX_LOG_ENTRIES) {
            break;
        }
    }
    fclose(file);
}

// Function to write a new log entry to the file
void write_log(const char* ip_address, const char* action) {
    if (log_count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Log limit reached\n");
        return;
    }
    
    char timestamp[20];
    get_current_timestamp(timestamp);
    snprintf(log_entries[log_count].timestamp, sizeof(log_entries[log_count].timestamp), "%s", timestamp);
    snprintf(log_entries[log_count].ip_address, sizeof(log_entries[log_count].ip_address), "%s", ip_address);
    snprintf(log_entries[log_count].action, sizeof(log_entries[log_count].action), "%s", action);
    log_count++;

    FILE* file = fopen(LOG_FILE, "a");
    if (file) {
        fprintf(file, "%s %s %s\n", timestamp, ip_address, action);
        fclose(file);
    } else {
        perror("Failed to open log file");
    }
}

// Function to detect potential intrusions based on log entries
void detect_intrusion() {
    int suspicious_activity_count = 0;
    char* last_ip = NULL;

    for (int i = 0; i < log_count; i++) {
        if (last_ip == NULL || strcmp(last_ip, log_entries[i].ip_address) != 0) {
            if (suspicious_activity_count > THRESHOLD) {
                printf("Suspicious activity detected from IP: %s, Actions: %d\n", last_ip, suspicious_activity_count);
            }
            last_ip = log_entries[i].ip_address;
            suspicious_activity_count = 1;
        } else {
            suspicious_activity_count++;
        }
    }

    // Check for the last IP
    if (suspicious_activity_count > THRESHOLD) {
        printf("Suspicious activity detected from IP: %s, Actions: %d\n", last_ip, suspicious_activity_count);
    }
}

// Function to simulate logging actions
void simulate_logging() {
    char* ip_addresses[] = {
        "192.168.0.1", "192.168.0.2", "192.168.0.2",
        "192.168.0.1", "192.168.0.1", "192.168.0.3",
        "192.168.0.1", "192.168.0.1", "192.168.0.4",
        "192.168.0.1", "192.168.0.2", "192.168.0.2"
    };
    
    for (int i = 0; i < 12; i++) {
        write_log(ip_addresses[i], "login");
        sleep(1); // Simulate delay
    }
}

int main() {
    // Read existing logs
    read_logs();
    
    // Simulate logging actions
    simulate_logging();

    // Detect potential intrusions
    detect_intrusion();

    return 0;
}