//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_SIZE 100
#define SUSPICIOUS_WORDS 5

const char *suspiciousWords[SUSPICIOUS_WORDS] = {
    "failed",
    "unauthorized",
    "malware",
    "attack",
    "intrusion"
};

// Log Entry Structure
typedef struct {
    char timestamp[20];
    char message[256];
} LogEntry;

// Global array of log entries
LogEntry logs[LOG_SIZE];
int logCount = 0;

// Function to get current timestamp
void getCurrentTimestamp(char *buffer, int size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

// Function to add a log entry
void addLogEntry(const char *message) {
    if (logCount < LOG_SIZE) {
        getCurrentTimestamp(logs[logCount].timestamp, sizeof(logs[logCount].timestamp));
        strncpy(logs[logCount].message, message, sizeof(logs[logCount].message));
        logCount++;
    } else {
        printf("Log is full! Can't add more entries.\n");
    }
}

// Function to check for suspicious activity
void checkForSuspiciousActivity(const char *message) {
    for (int i = 0; i < SUSPICIOUS_WORDS; i++) {
        if (strstr(message, suspiciousWords[i]) != NULL) {
            printf("🚨 Alert! Suspicious activity detected: %s\n", message);
            return;
        }
    }
    printf("😊 All clear, no suspicious activity in: %s\n", message);
}

// Function to simulate log monitoring
void monitorLogs() {
    printf("🌟 Starting the happy log monitoring! 🌟\n");
    const char *sampleMessages[] = {
        "User login successful.",
        "Failed login attempt by user123.",
        "Unauthorized access attempt detected.",
        "System is working perfectly!",
        "Malware detected in the system!",
        "Normal operation.",
        "Attacked from unknown source.",
        "The system is secure!"
    };

    for (int i = 0; i < 8; i++) {
        addLogEntry(sampleMessages[i]);
        checkForSuspiciousActivity(sampleMessages[i]);
    }
    printf("\n🗃️ Log monitoring completed! Total entries: %d\n", logCount);
}

// Function to display all logs
void displayLogs() {
    printf("\nHere are all the logs! 📜\n");
    for (int i = 0; i < logCount; i++) {
        printf("%s - %s\n", logs[i].timestamp, logs[i].message);
    }
}

// Main function
int main() {
    monitorLogs();
    displayLogs();
    printf("💻 Happy monitoring and stay secure! 💖\n");
    return 0;
}