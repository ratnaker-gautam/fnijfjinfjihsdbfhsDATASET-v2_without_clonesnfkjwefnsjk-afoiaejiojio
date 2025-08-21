//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_ATTEMPTS 5
#define LOG_SIZE 100
#define TIME_WINDOW 60 // Time window for detecting intrusions in seconds

typedef struct {
    char username[50];
    time_t timestamp;
} LogEntry;

LogEntry log_entries[LOG_SIZE];
int log_count = 0;

void log_event(const char *username) {
    if(log_count < LOG_SIZE) {
        strncpy(log_entries[log_count].username, username, 50);
        log_entries[log_count].timestamp = time(NULL);
        log_count++;
    } else {
        printf("Log size limit reached. Cannot log more events.\n");
    }
}

int check_intrusions(void) {
    int suspicious_count = 0;
    time_t current_time = time(NULL);
    
    for(int i = 0; i < log_count; i++) {
        if(difftime(current_time, log_entries[i].timestamp) <= TIME_WINDOW) {
            suspicious_count++;
        }
    }

    return suspicious_count;
}

void alert_user(int suspicious_count) {
    printf("ALERT: Detected %d suspicious login attempts in the last %d seconds!\n", suspicious_count, TIME_WINDOW);
    printf("Potential intrusion detected! Please investigate immediately!\n");
}

void simulate_login_attempts(void) {
    char *usernames[] = {"alice", "bob", "charlie"};
    int total_users = sizeof(usernames) / sizeof(usernames[0]);
    
    for (int attempt = 0; attempt < 10; attempt++) {
        int user_index = rand() % total_users;
        int failed_attempt = attempt % 6; // Simulate some failed attempts
        
        if (failed_attempt < MAX_ATTEMPTS) {
            printf("Failed login attempt by %s (Attempt %d)\n", usernames[user_index], failed_attempt + 1);
            log_event(usernames[user_index]);
        }
        
        sleep(1); // Pause for a second to simulate time between attempts
    }
}

int main(void) {
    srand(time(NULL)); // Seed the random number generator
    printf("Starting Intrusion Detection System...\n\n");

    simulate_login_attempts();
    printf("\nMonitoring for intrusions...\n");
    
    sleep(2); // Allow some time for log entries to accumulate

    int suspicious_count = check_intrusions();
    if (suspicious_count > MAX_ATTEMPTS) {
        alert_user(suspicious_count);
    } else {
        printf("No intrusions detected. All clear!\n");
    }

    printf("Monitoring complete. Exiting...\n");
    return 0;
}