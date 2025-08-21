//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define SUSPICIOUS_ACTIONS 3
#define LOG_FILE "intrusion_log.txt"

typedef struct {
    char ip[16];
    char action[50];
    time_t timestamp;
} LogEntry;

LogEntry logs[MAX_LOG_SIZE];
int log_count = 0;

void log_intrusion(const char *ip, const char *action) {
    if (log_count >= MAX_LOG_SIZE) {
        fprintf(stderr, "Log limit reached, no more entries can be added.\n");
        return;
    }
    
    strncpy(logs[log_count].ip, ip, sizeof(logs[log_count].ip) - 1);
    strncpy(logs[log_count].action, action, sizeof(logs[log_count].action) - 1);
    logs[log_count].timestamp = time(NULL);
    log_count++;

    printf("Intrusion logged from %s: %s\n", ip, action);
}

void save_logs() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        return;
    }
    for (int i = 0; i < log_count; i++) {
        fprintf(file, "%s | %s | %s", logs[i].ip, logs[i].action, ctime(&logs[i].timestamp));
    }
    fclose(file);
}

void signal_handler(int signum) {
    printf("Signal %d received. Saving logs...\n", signum);
    save_logs();
    exit(0);
}

void check_for_intrusions(const char *ip, const char *action) {
    if (strcmp(action, "unauthorized access") == 0) {
        log_intrusion(ip, action);
    }
}

void simulate_activity() {
    const char *ip_address = "192.168.1.100";
    const char *actions[SUSPICIOUS_ACTIONS] = {
        "normal login",
        "failed login attempt",
        "unauthorized access"
    };

    for (int i = 0; i < 10; i++) {
        int random = rand() % SUSPICIOUS_ACTIONS;
        printf("Activity %d: %s\n", i + 1, actions[random]);
        check_for_intrusions(ip_address, actions[random]);
        sleep(1);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    srand(time(NULL));

    printf("Starting Intrusion Detection System...\n");
    simulate_activity();
    save_logs();

    return 0;
}