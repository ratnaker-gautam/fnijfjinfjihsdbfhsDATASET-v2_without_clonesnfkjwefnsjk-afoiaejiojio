//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_EVENTS 100
#define EVENT_BUFFER_SIZE 256

typedef struct {
    char timestamp[30];
    char event_details[EVENT_BUFFER_SIZE];
} EventLog;

EventLog logs[MAX_EVENTS];
int log_index = 0;

void sigint_handler(int signum) {
    printf("\nExiting the Intrusion Detection System. Goodbye!\n");
    exit(0);
}

void add_log(const char *event_details) {
    if (log_index >= MAX_EVENTS) {
        printf("Log capacity reached, consider resetting!\n");
        return;
    }

    time_t now = time(NULL);
    strftime(logs[log_index].timestamp, sizeof(logs[log_index].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncpy(logs[log_index].event_details, event_details, EVENT_BUFFER_SIZE);
    log_index++;
}

void display_logs() {
    printf("\nEvent Logs:\n");
    for (int i = 0; i < log_index; i++) {
        printf("[%s] %s\n", logs[i].timestamp, logs[i].event_details);
    }
    printf("\n");
}

int detect_intrusion() {
    // Simulated logic for detecting intrusion
    int rand_val = rand() % 10; // Randomly generates a number between 0 - 9
    return rand_val < 3; // Intrusion detected if < 3 (30% chance)
}

void monitor_system() {
    while (1) {
        sleep(5); // Monitor every 5 seconds
        if (detect_intrusion()) {
            add_log("Intrusion detected! Immediate action required!");
            printf("Intrusion detected! Logged the event.\n");
        } else {
            add_log("System normal, no intrusion detected.");
            printf("System normal.\n");
        }
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));
    
    // Set up signal handler for graceful exit
    signal(SIGINT, sigint_handler);

    printf("Welcome to the Exciting Intrusion Detection System!\n");
    printf("Monitoring your system for potential threats...\n");

    monitor_system();
    
    // This code will never reach here due to infinite loop in monitor_system
    display_logs();
    return 0;
}