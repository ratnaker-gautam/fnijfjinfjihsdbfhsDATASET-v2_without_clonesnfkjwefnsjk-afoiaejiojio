//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_ENTRIES 100
#define MAX_IP_LENGTH 16
#define THRESHOLD 5

typedef struct {
    char ip_address[MAX_IP_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];
int log_count = 0;

void log_event(const char* ip) {
    if (log_count < MAX_LOG_ENTRIES) {
        strncpy(log_entries[log_count].ip_address, ip, MAX_IP_LENGTH - 1);
        log_entries[log_count].ip_address[MAX_IP_LENGTH - 1] = '\0';
        log_entries[log_count].timestamp = time(NULL);
        log_count++;
    } else {
        printf("Log is full, consider processing or resetting logs.\n");
    }
}

void detect_intrusion() {
    printf("Analyzing logs for potential intrusions:\n");
    
    for (int i = 0; i < log_count; i++) {
        int count = 1;    // Count occurrences of a given IP
        for (int j = i + 1; j < log_count; j++) {
            if (strcmp(log_entries[i].ip_address, log_entries[j].ip_address) == 0) {
                count++;
            }
        }

        if (count > THRESHOLD) {
            printf("Potential intrusion detected from IP: %s, Count: %d\n", 
                    log_entries[i].ip_address, count);
        }
    }
}

void print_logs() {
    printf("\nCurrent log entries:\n");
    for (int i = 0; i < log_count; i++) {
        printf("IP: %s, Time: %s", 
                log_entries[i].ip_address, ctime(&log_entries[i].timestamp));
    }
}

void simulate_events() {
    char *example_ips[] = {
        "192.168.1.1", 
        "192.168.1.2", 
        "192.168.1.1", 
        "192.168.1.2", 
        "192.168.1.1", 
        "192.168.1.3", 
        "192.168.1.1", 
        "192.168.1.4", 
        "192.168.1.1",
        "10.0.0.1"
    };

    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        int random_index = rand() % 10;
        log_event(example_ips[random_index]);
        sleep(1); // simulate delay between events
    }
}

int main() {
    printf("Intrusion Detection System Initialization...\n");

    // Simulate some log events
    simulate_events();

    // Print current logs
    print_logs();

    // Detect potential intrusions based on current logs
    detect_intrusion();

    return 0;
}