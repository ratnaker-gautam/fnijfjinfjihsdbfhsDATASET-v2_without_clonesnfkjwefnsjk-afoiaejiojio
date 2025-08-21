//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_SIGNATURES 10
#define LOG_FILE "intrusion_log.txt"

typedef struct {
    char signature[100];
} Signature;

typedef struct {
    Signature signatures[MAX_SIGNATURES];
    int count;
} SignatureDatabase;

SignatureDatabase db;

void init_signature_database() {
    strcpy(db.signatures[0].signature, "failed login");
    strcpy(db.signatures[1].signature, "suspicious activity");
    strcpy(db.signatures[2].signature, "access denied");
    strcpy(db.signatures[3].signature, "port scan");
    strcpy(db.signatures[4].signature, "malware detected");
    db.count = 5;
}

bool detect_intrusion(const char *log_line) {
    for (int i = 0; i < db.count; i++) {
        if (strstr(log_line, db.signatures[i].signature) != NULL) {
            return true;
        }
    }
    return false;
}

void log_intrusion(const char *log_line) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        fprintf(file, "[%ld] Intrusion Detected: %s\n", time(NULL), log_line);
        fclose(file);
    } else {
        perror("Failed to open log file");
    }
}

void handle_signal(int signum) {
    printf("Signal %d received. Exiting the IDS.\n", signum);
    exit(0);
}

void monitor_logs(const char *log_file) {
    FILE *file = fopen(log_file, "r");
    if (!file) {
        perror("Could not open log file for monitoring");
        return;
    }

    char log_line[MAX_LOG_SIZE];
    while (fgets(log_line, sizeof(log_line), file)) {
        if (detect_intrusion(log_line)) {
            log_intrusion(log_line);
            printf("Intrusion detected and logged: %s", log_line);
        }
        usleep(1000); // Simulate a delay for monitoring
    }

    fclose(file);
}

void create_log_file(const char *log_file) {
    FILE *file = fopen(log_file, "w");
    if (!file) {
        perror("Could not create log file");
        return;
    }
    fclose(file);
}

void simulate_activity(const char *log_file) {
    const char *activities[] = {
        "User1: failed login attempt",
        "User2: valid login",
        "User3: suspicious activity detected",
        "User4: access denied for unauthorized action",
        "User1: malware detected in the system",
        "User5: routine check",
        "User6: port scan activity observed"
    };

    FILE *file = fopen(log_file, "a");
    if (!file) {
        perror("Could not create activities log file");
        return;
    }

    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        fprintf(file, "%s\n", activities[rand() % 7]);
        usleep(500000); // Simulate some delay between activities
    }

    fclose(file);
}

int main() {
    signal(SIGINT, handle_signal); // Handle Ctrl+C interrupt

    init_signature_database();
    
    create_log_file(LOG_FILE);
    simulate_activity(LOG_FILE);
    
    printf("Starting Intrusion Detection System...\n");
    monitor_logs(LOG_FILE);
    
    return 0;
}