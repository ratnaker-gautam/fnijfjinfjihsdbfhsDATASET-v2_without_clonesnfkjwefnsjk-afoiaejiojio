//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_SIZE 1024
#define MAX_SUSPICIOUS_ENTRIES 100

typedef struct {
    time_t timestamp;
    char source_ip[16];
    char action[50];
} LogEntry;

LogEntry suspicious_logs[MAX_SUSPICIOUS_ENTRIES];
int log_count = 0;

void log_event(const char* source_ip, const char* action) {
    if (log_count < MAX_SUSPICIOUS_ENTRIES) {
        suspicious_logs[log_count].timestamp = time(NULL);
        strncpy(suspicious_logs[log_count].source_ip, source_ip, sizeof(suspicious_logs[log_count].source_ip) - 1);
        strncpy(suspicious_logs[log_count].action, action, sizeof(suspicious_logs[log_count].action) - 1);
        log_count++;
    } else {
        printf("Maximum log entries reached, unable to log more events\n");
    }
}

void display_logs() {
    printf("Suspicious Activity Logs:\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%s] IP: %s, Action: %s\n", ctime(&suspicious_logs[i].timestamp), suspicious_logs[i].source_ip, suspicious_logs[i].action);
    }
}

int simulate_incursion(int chance) {
    return rand() % 100 < chance;  // Randomly generate true or false based on chance
}

void run_intrusion_detection() {
    const char* sample_ips[] = {
        "192.168.1.10", 
        "192.168.1.20", 
        "192.168.1.30", 
        "192.168.1.40", 
        "192.168.1.50"
    };
    
    const char* actions[] = {
        "Unauthorized Access Attempt",
        "Malware Detected",
        "Excessive Login Failures",
        "Port Scanning",
        "SQL Injection Attempt"
    };
    
    for (int i = 0; i < 30; i++) {
        // Simulate random intrusion activities
        if (simulate_incursion(30)) {
            const char* random_ip = sample_ips[rand() % (sizeof(sample_ips) / sizeof(sample_ips[0]))];
            const char* random_action = actions[rand() % (sizeof(actions) / sizeof(actions[0]))];
            log_event(random_ip, random_action);
        }
        sleep(rand() % 2 + 1);
    }
}

int main() {
    srand(time(NULL));  // Seed for randomness
    printf("Starting Intrusion Detection System...\n");

    run_intrusion_detection();
    display_logs();

    return 0;
}