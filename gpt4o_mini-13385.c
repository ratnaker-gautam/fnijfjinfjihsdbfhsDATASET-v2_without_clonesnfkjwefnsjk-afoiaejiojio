//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "system_logs.txt"
#define SUSPICIOUS_WORD_COUNT 3
#define MAX_KEYWORD_LENGTH 50

const char *suspicious_keywords[SUSPICIOUS_WORD_COUNT] = {
    "failed password",
    "unauthorized access",
    "root user"
};

// Function declarations
void check_logs();
void alert(const char *keyword, const char *line, const char *timestamp);
void log_event(const char *message);
void current_time(char *buf, size_t buf_size);

int main() {
    log_event("IDS started monitoring logs.");
    
    while (1) {
        check_logs();
        sleep(10); // Check logs every 10 seconds
    }
    
    return 0;
}

// Function to check logs for suspicious activity
void check_logs() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }

    char line[256];
    char timestamp[20];
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < SUSPICIOUS_WORD_COUNT; i++) {
            if (strstr(line, suspicious_keywords[i]) != NULL) {
                current_time(timestamp, sizeof(timestamp));
                alert(suspicious_keywords[i], line, timestamp);
                break; // To prevent multiple alerts from the same line
            }
        }
    }

    fclose(file);
}

// Function to alert on suspicious activity
void alert(const char *keyword, const char *line, const char *timestamp) {
    printf("ALERT! Suspicious activity detected:\n");
    printf("Timestamp: %s\n", timestamp);
    printf("Keyword: %s\n", keyword);
    printf("Log Entry: %s", line);
    log_event(line); // Log the event
}

// Function to log events to a file
void log_event(const char *message) {
    FILE *log_file = fopen("intrusion_alerts.txt", "a");
    if (log_file != NULL) {
        fprintf(log_file, "%s\n", message);
        fclose(log_file);
    } else {
        perror("Failed to write to alert log");
    }
}

// Function to get the current time in a formatted string
void current_time(char *buf, size_t buf_size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buf, buf_size, "%Y-%m-%d %H:%M:%S", tm_info);
}