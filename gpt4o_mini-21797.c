//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_ENTRY_LENGTH 256

typedef struct {
    char timestamp[20];
    char ip_address[16];
    char action[16];
} LogEntry;

LogEntry logs[MAX_LOG_ENTRIES];
int log_count = 0;

void record_log(const char *ip_address, const char *action) {
    if (log_count >= MAX_LOG_ENTRIES) {
        printf("Log is full, cannot record more entries.\n");
        return;
    }
    
    time_t now = time(NULL);
    strftime(logs[log_count].timestamp, sizeof(logs[log_count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncpy(logs[log_count].ip_address, ip_address, sizeof(logs[log_count].ip_address) - 1);
    strncpy(logs[log_count].action, action, sizeof(logs[log_count].action) - 1);
    
    log_count++;
}

int detect_intrusion() {
    int failed_attempts = 0;
    const char *suspect_ip = "192.168.1.100"; // Example suspect IP
    
    for (int i = 0; i < log_count; i++) {
        if (strcmp(logs[i].ip_address, suspect_ip) == 0 &&
            strcmp(logs[i].action, "FAIL") == 0) {
            failed_attempts++;
        }
    }
    
    return failed_attempts > 3; // Trigger alarm if more than 3 failed attempts
}

void print_logs() {
    printf("----- Access Logs -----\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%s] %s: %s\n", logs[i].timestamp, logs[i].ip_address, logs[i].action);
    }
}

int main() {
    // Simulating log entries
    record_log("192.168.1.1", "SUCCESS");
    record_log("192.168.1.100", "FAIL");
    record_log("192.168.1.100", "FAIL");
    record_log("192.168.1.100", "FAIL");
    record_log("192.168.1.2", "SUCCESS");
    record_log("192.168.1.100", "FAIL");
    
    // Print logs
    print_logs();
    
    // Detect intrusion
    if (detect_intrusion()) {
        printf("Intrusion detected from IP: 192.168.1.100\n");
    } else {
        printf("No intrusion detected.\n");
    }
    
    return 0;
}