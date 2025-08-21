//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LOG_SIZE 1024
#define MAX_RULES 10
#define LOG_FILE "/var/log/intrusion_detection.log"

typedef struct {
    char pattern[50];
    char action[50];
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void load_rules() {
    // Example rules, these can be placed in a config file
    strncpy(rules[0].pattern, "failed login", 50);
    strncpy(rules[0].action, "notify admin", 50);
    
    strncpy(rules[1].pattern, "suspicious connection", 50);
    strncpy(rules[1].action, "drop connection", 50);
    
    rule_count = 2; // Update rule count based on loaded rules
}

void log_event(const char *event) {
    int fd = open(LOG_FILE, O_RDWR | O_APPEND | O_CREAT, 0644);
    if (fd < 0) {
        perror("Failed to open log file");
        return;
    }
    
    write(fd, event, strlen(event));
    write(fd, "\n", 1);
    
    close(fd);
}

void handle_intrusion(const char *event) {
    log_event(event);
    for (int i = 0; i < rule_count; i++) {
        if (strstr(event, rules[i].pattern)) {
            printf("Action: %s for event: %s\n", rules[i].action, event);
            // Here you would implement the actual actions like notifying admin or blocking IP.
            break;
        }
    }
}

void sigint_handler(int sig) {
    printf("\nShutting down Intrusion Detection System...\n");
    exit(0);
}

void monitor_logs() {
    // Dummy log monitor that simulates checking logs (in real world, you would parse logs)
    const char *events[] = {
        "User A failed login attempt",
        "User B failed login attempt",
        "User C successful login",
        "User D suspicious connection detected",
        NULL
    };
    
    for (int i = 0; events[i] != NULL; i++) {
        handle_intrusion(events[i]);
        sleep(1); // Simulate time interval between log monitoring
    }
}

int main() {
    signal(SIGINT, sigint_handler);
    load_rules();
    
    printf("Starting Intrusion Detection System...\n");
    monitor_logs();
    
    return 0;
}