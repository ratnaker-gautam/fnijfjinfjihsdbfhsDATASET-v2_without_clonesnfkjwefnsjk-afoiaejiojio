//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define LOG_FILE "/var/log/auth.log" // Change to your system's relevant log file
#define OUTPUT_FILE "suspicious_log.txt"
#define BUFFER_SIZE 512
#define THRESHOLD 5

typedef struct {
    char keyword[50];
    int count;
} Alert;

Alert alerts[10];   // Store keywords for alerts
int alert_count = 0; // Number of keywords
int suspicious_activity = 0; // Tracks if suspicious activity is detected

void initialize_alerts() {
    strcpy(alerts[0].keyword, "failed password");
    strcpy(alerts[1].keyword, "authentication failure");
    strcpy(alerts[2].keyword, "user not found");
    strcpy(alerts[3].keyword, "invalid user");
    strcpy(alerts[4].keyword, "root access");
    alert_count = 5;
}

void log_suspicious_activity(const char *log_entry) {
    FILE *output = fopen(OUTPUT_FILE, "a");
    if (output) {
        time_t now = time(NULL);
        fprintf(output, "Suspicious Activity Detected: %s\n", log_entry);
        fprintf(output, "Timestamp: %s", ctime(&now));
        fclose(output);
    } else {
        perror("Error opening alert log file");
    }
}

void check_for_suspicious_activity(const char *line) {
    for (int i = 0; i < alert_count; i++) {
        if (strstr(line, alerts[i].keyword)) {
            alerts[i].count++;
            suspicious_activity++;
            printf("Alert: %s detected in log.\n", alerts[i].keyword);
            if (alerts[i].count >= THRESHOLD) {
                char log_entry[BUFFER_SIZE];
                snprintf(log_entry, BUFFER_SIZE, "Keyword: %s", alerts[i].keyword);
                log_suspicious_activity(log_entry);
            }
            break;
        }
    }
}

void monitor_logs() {
    FILE *logfile = fopen(LOG_FILE, "r");
    if (!logfile) {
        perror("Error opening log file");
        return;
    }

    char buffer[BUFFER_SIZE];
    
    while (fgets(buffer, sizeof(buffer), logfile)) {
        check_for_suspicious_activity(buffer);
    }
    
    fclose(logfile);
}

int main() {
    initialize_alerts();

    printf("Starting Intrusion Detection System...\n");
    
    // Infinite loop to keep monitoring
    while (1) {
        printf("Monitoring logs...\n");
        monitor_logs();
        sleep(10);  // Wait for 10 seconds before checking again
    }

    return 0;
}