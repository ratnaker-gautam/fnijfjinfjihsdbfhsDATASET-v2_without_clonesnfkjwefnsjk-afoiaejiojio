//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOGS 100
#define LOG_FILE "intrusion_log.txt"

typedef enum { NO_INTRUSION, POTENTIAL_INTRUSION, CONFIRMED_INTRUSION } IntrusionStatus;
typedef struct {
    char ip_address[16];
    char time_stamp[20];
    IntrusionStatus status;
} LogEntry;

LogEntry logs[MAX_LOGS];
int log_count = 0;

void log_intrusion(const char *ip, IntrusionStatus status) {
    if (log_count >= MAX_LOGS) {
        printf("Log full, cannot log more entries.\n");
        return;
    }
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);

    strftime(logs[log_count].time_stamp, sizeof(logs[log_count].time_stamp), "%Y-%m-%d %H:%M:%S", tm_info);
    strncpy(logs[log_count].ip_address, ip, sizeof(logs[log_count].ip_address));
    logs[log_count].status = status;
    
    log_count++;
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        fprintf(file, "IP: %s, Time: %s, Status: %d\n", ip, logs[log_count - 1].time_stamp, status);
        fclose(file);
    } else {
        printf("Failed to open log file.\n");
    }
}

void monitor_network_activity() {
    // Simulate a simple network monitoring routine.
    char ip_to_check[16];
    
    // Simulating network checks with random IP addresses
    for (int i = 0; i < 10; i++) {
        snprintf(ip_to_check, sizeof(ip_to_check), "192.168.1.%d", 1 + rand() % 254);
        IntrusionStatus status = rand() % 3; // Randomly select a status
        
        switch(status) {
            case NO_INTRUSION:
                printf("No intrusion detected from IP: %s\n", ip_to_check);
                break;
            case POTENTIAL_INTRUSION:
                printf("Potential intrusion detected from IP: %s!\n", ip_to_check);
                log_intrusion(ip_to_check, status);
                break;
            case CONFIRMED_INTRUSION:
                printf("Confirmed intrusion from IP: %s!\n", ip_to_check);
                log_intrusion(ip_to_check, status);
                break;
        }
        sleep(1); // Simulating time delay between checks
    }
}

void print_logs() {
    printf("=== Intrusion Logs ===\n");
    for (int i = 0; i < log_count; i++) {
        printf("Log %d: IP: %s, Time: %s, Status: %d\n", i + 1, logs[i].ip_address, logs[i].time_stamp, logs[i].status);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    printf("Starting Intrusion Detection System...\n");
    monitor_network_activity();
    print_logs();

    return 0;
}