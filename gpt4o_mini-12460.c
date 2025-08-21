//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_SIZE 100
#define TIME_FRAME 60 // seconds
#define MAX_FAILED_ATTEMPTS 5

typedef struct {
    char ip_address[16];
    time_t timestamp;
    int success; // 1 for success, 0 for failure
} LogEntry;

LogEntry logs[LOG_SIZE];
int log_count = 0;

void log_attempt(const char *ip, int success) {
    if (log_count < LOG_SIZE) {
        strncpy(logs[log_count].ip_address, ip, 15);
        logs[log_count].ip_address[15] = '\0';
        logs[log_count].timestamp = time(NULL);
        logs[log_count].success = success;
        log_count++;
    } else {
        printf("Log is full. Unable to log new attempt.\n");
    }
}

void check_intrusions() {
    for (int i = 0; i < log_count; i++) {
        int failed_attempts = 0;
        for (int j = i; j < log_count; j++) {
            if (strcmp(logs[i].ip_address, logs[j].ip_address) == 0 &&
                difftime(logs[j].timestamp, logs[i].timestamp) <= TIME_FRAME) {
                if (logs[j].success == 0) {
                    failed_attempts++;
                }
            }
        }
        if (failed_attempts >= MAX_FAILED_ATTEMPTS) {
            printf("ALERT: Possible intrusion from IP: %s\n", logs[i].ip_address);
        }
    }
}

void simulate_login_attempts() {
    log_attempt("192.168.1.1", 0); // Failed
    log_attempt("192.168.1.1", 0); // Failed
    log_attempt("192.168.1.1", 0); // Failed
    log_attempt("192.168.1.1", 0); // Failed
    log_attempt("192.168.1.1", 0); // Failed
    log_attempt("192.168.1.2", 1); // Successful
    log_attempt("192.168.1.2", 0); // Failed
    log_attempt("192.168.1.3", 0); // Failed
    log_attempt("192.168.1.1", 0); // Failed
    log_attempt("192.168.1.1", 0); // Failed
}

int main() {
    printf("Welcome to the Peaceful Intrusion Detection System!\n");
    printf("Monitoring login attempts...\n");

    simulate_login_attempts();
    
    check_intrusions();

    return 0;
}