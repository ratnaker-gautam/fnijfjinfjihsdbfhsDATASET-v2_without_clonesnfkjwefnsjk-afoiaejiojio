//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "intrusion_log.txt"
#define THREAT_WORD "malicious"
#define ALERT_THRESHOLD 5

typedef struct {
    char timestamp[20];
    char message[256];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void log_event(const char *message) {
    if (logCount < MAX_LOG_ENTRIES) {
        time_t now = time(NULL);
        strftime(logEntries[logCount].timestamp, sizeof(logEntries[logCount].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        strncpy(logEntries[logCount].message, message, sizeof(logEntries[logCount].message));
        logCount++;
    } else {
        printf("Log is full! Cannot log new events.\n");
    }
}

void write_log_to_file() {
    int fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) {
        perror("Failed to open log file");
        return;
    }

    for (int i = 0; i < logCount; i++) {
        dprintf(fd, "[%s] %s\n", logEntries[i].timestamp, logEntries[i].message);
    }
    close(fd);
}

void check_for_intrusions(const char *input) {
    if (strstr(input, THREAT_WORD) != NULL) {
        static int threatCount = 0;
        threatCount++;

        char message[256];
        snprintf(message, sizeof(message), "Detected threat: %s", input);
        log_event(message);

        if (threatCount >= ALERT_THRESHOLD) {
            printf("ALERT! Intrusion detected: %s\n", input);
            threatCount = 0;  // Reset after alert
        }
    }
}

void run_intrusion_detection_system() {
    char buffer[512];
    printf("Intrusion Detection System Running...\n");

    while (1) {
        printf("Enter a log entry (type 'exit' to quit): ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character

        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        check_for_intrusions(buffer);
    }

    write_log_to_file();
    printf("Logs written to %s\n", LOG_FILE);
}

int main() {
    run_intrusion_detection_system();
    return 0;
}