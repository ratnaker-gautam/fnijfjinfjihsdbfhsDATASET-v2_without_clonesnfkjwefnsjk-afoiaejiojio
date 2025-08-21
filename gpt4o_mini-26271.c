//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_SIZE 100
#define ALARM_THRESHOLD 5

// Structure to hold log entry information
typedef struct {
    time_t timestamp;
    char message[256];
} LogEntry;

// Global array to hold log entries
LogEntry logEntries[LOG_SIZE];
int logIndex = 0;

// Function to log events
void logEvent(const char *message) {
    if (logIndex < LOG_SIZE) {
        logEntries[logIndex].timestamp = time(NULL);
        strncpy(logEntries[logIndex].message, message, 255);
        logEntries[logIndex].message[255] = '\0'; // Ensure null termination
        logIndex++;
    } else {
        printf("Log is full! Please review.\n");
        // Consider implementing log rolling or flushing methods
    }
    printf("Event Logged: %s\n", message);
}

// Function to simulate intrusion detection
void monitorNetwork() {
    int intrusionAttempts = 0;

    for (int i = 0; i < 15; i++) { // Simulating multiple checks
        sleep(1); // Simulate time delay
        int detected = rand() % 2; // Simulate random intrusion detection

        if (detected) {
            intrusionAttempts++;
            char logMessage[256];
            snprintf(logMessage, sizeof(logMessage), "Intrusion attempt detected!");
            logEvent(logMessage);
        } else {
            char logMessage[256];
            snprintf(logMessage, sizeof(logMessage), "No intrusion detected.");
            logEvent(logMessage);
        }

        if (intrusionAttempts >= ALARM_THRESHOLD) {
            printf("=== ALARM! Multiple Intrusion Attempts Detected! ===\n");
            break; // Break if threshold is exceeded
        }
    }
}

// Function to display log entries
void displayLogs() {
    printf("\n--- Logs ---\n");
    for (int i = 0; i < logIndex; i++) {
        char *timeString = ctime(&logEntries[i].timestamp);
        printf("[%s] %s\n", timeString, logEntries[i].message);
    }
}

int main() {
    printf("🚀 Welcome to the C Intrusion Detection System! 🚀\n\n");
    srand(time(NULL)); // Seed the random number generator

    monitorNetwork(); // Start monitoring the network

    printf("\n💾 Displaying logs...\n");
    displayLogs(); // Show logged events

    printf("\n👋 Exiting the Intrusion Detection System. Stay safe!\n");
    return 0;
}