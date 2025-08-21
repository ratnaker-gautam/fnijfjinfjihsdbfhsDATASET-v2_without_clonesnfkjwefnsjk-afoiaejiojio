//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "system.log"
#define SUSPICIOUS_KEYWORDS 5
#define KEYWORD_LENGTH 20
#define MAX_LINE_LENGTH 256

const char *suspicious_keywords[SUSPICIOUS_KEYWORDS] = {
    "failed password",
    "unauthorized access",
    "root",
    "exec",
    "attempt"
};

void log_event(const char *message) {
    FILE *log = fopen(LOG_FILE, "a");
    if (!log) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    time_t now = time(NULL);
    fprintf(log, "[%s] %s\n", ctime(&now), message);
    fclose(log);
}

int check_for_intrusions(const char *line) {
    for (int i = 0; i < SUSPICIOUS_KEYWORDS; i++) {
        if (strstr(line, suspicious_keywords[i]) != NULL) {
            return 1; // Suspicious activity detected
        }
    }
    return 0; // No suspicious activities
}

void monitor_log_file(const char *file_name) {
    FILE *log = fopen(file_name, "r");
    if (!log) {
        perror("Failed to open system log");
        exit(EXIT_FAILURE);
    }

    fseek(log, 0, SEEK_END); // Move to the end of the log file
    long last_position = ftell(log);

    while (1) {
        sleep(5); // Wait for 5 seconds before checking logs again
        fseek(log, last_position, SEEK_SET);
        
        char line[MAX_LINE_LENGTH];
        while (fgets(line, sizeof(line), log)) {
            if (check_for_intrusions(line)) {
                printf("Intrusion detected: %s", line);
                log_event(line);
            }
        }
        last_position = ftell(log);
    }

    fclose(log);
}

void create_log_file() {
    FILE *log = fopen(LOG_FILE, "w");
    if (!log) {
        perror("Failed to create log file");
        exit(EXIT_FAILURE);
    }
    fclose(log);
}

void generate_dummy_log() {
    FILE *log = fopen(LOG_FILE, "a");
    if (!log) {
        perror("Failed to open log file for writing");
        exit(EXIT_FAILURE);
    }

    const char *dummy_logs[] = {
        "login user1 success",
        "failed password for user2",
        "unauthorized access attempt by user3",
        "user4 exec command",
        "user5 failed password",
        "root access granted",
        "user6 accessed the system",
        "failed password for user7"
    };

    for (int i = 0; i < 20; i++) {
        fprintf(log, "%s\n", dummy_logs[rand() % (sizeof(dummy_logs) / sizeof(dummy_logs[0]))]);
        sleep(1); // Simulate time interval between log entries
    }
    
    fclose(log);
}

int main() {
    srand(time(NULL));
    create_log_file();
    generate_dummy_log();
    
    printf("Monitoring the log file for suspicious activities...\n");
    monitor_log_file(LOG_FILE);

    return 0;
}