//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_PATTERNS 5

// Structure to hold a pattern and its description
typedef struct {
    char pattern[MAX_LOG_SIZE];
    char description[MAX_LOG_SIZE];
} IntrusionPattern;

// Function to log events
void log_event(const char *event) {
    printf("[INFO]: %s\n", event);
}

// Function to check for intrusion patterns
void check_for_intrusions(const char *log_entry, IntrusionPattern patterns[], int num_patterns) {
    for (int i = 0; i < num_patterns; i++) {
        if (strstr(log_entry, patterns[i].pattern)) {
            log_event(patterns[i].description);
            printf("ALERT: Detected pattern '%s' - %s\n", patterns[i].pattern, patterns[i].description);
        }
    }
}

// Main function
int main() {
    // Define some common intrusion patterns
    IntrusionPattern patterns[MAX_PATTERNS] = {
        {"failed login", "Potential brute force attack detected!"},
        {"unauthorized access", "Whoa! Someone's trying to sneak in!"},
        {"SQL injection", "Watch out! SQL injection attempt detected!"},
        {"port scan", "Hey! Someone is scanning our ports!"},
        {"malware", "Alert! Malware detected in the system!"}
    };

    // Simulating log monitoring
    char *logs[] = {
        "User johndoe failed login 3 times.",
        "Unauthorized access attempt on admin panel.",
        "User's input contains SQL injection: DROP TABLE.",
        "Port scanning detected on port 80.",
        "A new malware strain was introduced in the server."
    };

    // Simulate monitoring the logs
    size_t num_logs = sizeof(logs) / sizeof(logs[0]);
    log_event("Starting Intrusion Detection System...");

    for (size_t i = 0; i < num_logs; i++) {
        printf("[LOG]: %s\n", logs[i]);
        check_for_intrusions(logs[i], patterns, MAX_PATTERNS);
    }

    log_event("Intrusion Detection System is stopping. Stay safe!");

    return 0;
}