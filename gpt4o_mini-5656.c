//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    time_t timestamp;
    char message[ENTRY_LENGTH];
} LogEntry;

LogEntry logs[MAX_LOG_ENTRIES];
int log_index = 0;

void log_event(const char *message) {
    if (log_index < MAX_LOG_ENTRIES) {
        logs[log_index].timestamp = time(NULL);
        snprintf(logs[log_index].message, ENTRY_LENGTH, "%s", message);
        log_index++;
    } else {
        printf("Log is full! Can't log new events.\n");
    }
}

void display_logs() {
    printf("\n--- Intrusion Detection Logs ---\n");
    for (int i = 0; i < log_index; i++) {
        char buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logs[i].timestamp);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);

        printf("[%s] %s\n", buffer, logs[i].message);
    }
    printf("-------------------------------\n");
}

void simulated_attack_detection() {
    // Simulate detection of unauthorized access attempts
    const char *events[] = {
        "User 'alice' logged in.",
        "User 'bob' failed to log in - incorrect password.",
        "User 'charlie' logged in successfully.",
        "User 'alice' attempted to access restricted files.",
        "User 'bob' logged in successfully.",
        "User 'eve' logged in from a new IP address."
    };

    for (int i = 0; i < sizeof(events)/sizeof(events[0]); i++) {
        log_event(events[i]);
        sleep(1); // wait for 1 second between events
    }
}

int main() {
    printf("Starting Intrusion Detection System...\n");
    
    simulated_attack_detection();

    display_logs();

    return 0;
}