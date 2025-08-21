//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <time.h>

#define LOGFILE "intrusion_log.txt"
#define MAX_INPUT 1024
#define THRESHOLD 5

typedef struct {
    char timestamp[30];
    char ip_address[16];
    char action[30];
} LogEntry;

void log_event(const char* ip_address, const char* action) {
    FILE *log_file = fopen(LOGFILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }
    
    LogEntry log_entry;
    time_t now = time(NULL);
    strftime(log_entry.timestamp, sizeof(log_entry.timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcpy(log_entry.ip_address, ip_address);
    strcpy(log_entry.action, action);
    
    fprintf(log_file, "[%s] IP: %s - Action: %s\n", log_entry.timestamp, log_entry.ip_address, log_entry.action);
    fclose(log_file);
}

int check_intrusion(const char* ip_address) {
    FILE *log_file = fopen(LOGFILE, "r");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return -1;
    }

    char line[MAX_INPUT];
    int count = 0;

    while (fgets(line, sizeof(line), log_file)) {
        if (strstr(line, ip_address) != NULL) {
            count++;
        }
    }
    fclose(log_file);
    return count;
}

void detect_intrusion(const char* ip_address) {
    int attempts = check_intrusion(ip_address);
    if (attempts < 0) {
        printf("Error checking for intrusion attempts.\n");
        return;
    }

    if (attempts > THRESHOLD) {
        printf("Intrusion detected from IP: %s. Attempt count: %d\n", ip_address, attempts);
    } else {
        printf("No intrusion detected from IP: %s. Attempt count: %d\n", ip_address, attempts);
    }
}

void simulate_attack(const char* ip_address) {
    for (int i = 0; i < THRESHOLD + 2; i++) {
        log_event(ip_address, "failed login attempt");
        sleep(1); // Simulate delay between attempts
    }
}

int main() {
    char ip_address[16];
    
    printf("Enter the IP address to monitor: ");
    scanf("%15s", ip_address);
    
    // Simulate some failed login attempts
    simulate_attack(ip_address);
    
    // Detect if any intrusion has occurred
    detect_intrusion(ip_address);
    
    return 0;
}