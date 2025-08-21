//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_ENTRIES 100
#define MAX_RULES 50
#define MAX_IP_LENGTH 16
#define LOG_FILE "intrusion_log.txt"

// Structure to store IP Addresses
typedef struct {
    char ip[MAX_IP_LENGTH];
} IP_Address;

// Structure to store intrusion detection rules
typedef struct {
    IP_Address blocked_ips[MAX_RULES];
    int rule_count;
} IDS_Rules;

// Structure to hold log entries
typedef struct {
    char timestamp[20];
    char ip[MAX_IP_LENGTH];
    char action[50];
} Log_Entry;

// Global variables
Log_Entry logs[MAX_LOG_ENTRIES];
int log_count = 0;
IDS_Rules rules;

// Function to initialize the IDS rules
void initialize_rules() {
    rules.rule_count = 0;
    // Test blocked IPs
    strcpy(rules.blocked_ips[rules.rule_count++].ip, "192.168.1.100");
    strcpy(rules.blocked_ips[rules.rule_count++].ip, "10.0.0.200");
}

// Function to log intrusion attempts
void log_entry(const char *ip, const char *action) {
    if (log_count < MAX_LOG_ENTRIES) {
        time_t now = time(NULL);
        strftime(logs[log_count].timestamp, sizeof(logs[log_count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        strcpy(logs[log_count].ip, ip);
        strcpy(logs[log_count].action, action);
        log_count++;
    }
}

// Function to check if an IP is blocked
int is_ip_blocked(const char *ip) {
    for (int i = 0; i < rules.rule_count; i++) {
        if (strcmp(rules.blocked_ips[i].ip, ip) == 0) {
            return 1; // IP is blocked
        }
    }
    return 0; // IP is not blocked
}

// Function to display logs
void display_logs() {
    printf("\n--- Intrusion Logs ---\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%s] IP: %s Action: %s\n", logs[i].timestamp, logs[i].ip, logs[i].action);
    }
}

// Function to save logs to a file
void save_logs() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        for (int i = 0; i < log_count; i++) {
            fprintf(file, "[%s] IP: %s Action: %s\n", logs[i].timestamp, logs[i].ip, logs[i].action);
        }
        fclose(file);
    } else {
        perror("Could not open log file");
    }
}

// Simulate intrusion detection
void simulate_intrusion(const char *ip) {
    printf("Scanning IP: %s\n", ip);
    
    // Check if the IP is blocked
    if (is_ip_blocked(ip)) {
        printf("Intrusion detected from blocked IP: %s\n", ip);
        log_entry(ip, "Blocked Intrusion Attempt");
    } else {
        printf("No intrusion detected from IP: %s\n", ip);
        log_entry(ip, "Normal Access");
    }
}

int main() {
    initialize_rules();
    
    // Setup a sample list of IPs to scan
    const char *sample_ips[] = {
        "192.168.1.100", // blocked
        "10.0.0.200",    // blocked
        "192.168.1.101", // allowed
        "172.16.0.5",    // allowed
        "10.0.0.200"     // blocked
    };
    
    int sample_count = sizeof(sample_ips) / sizeof(sample_ips[0]);
    
    // Scan each sample IP
    for (int i = 0; i < sample_count; i++) {
        simulate_intrusion(sample_ips[i]);
    }
    
    // Display logs
    display_logs();
    
    // Save logs to file
    save_logs();
    
    return 0;
}