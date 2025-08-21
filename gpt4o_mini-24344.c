//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

// Define some constants for the code
#define MAX_ENTRIES 100
#define MAX_LOG_LENGTH 256
#define BUFFER_SIZE 512

// Struct to hold log entry
typedef struct {
    time_t timestamp;
    char log[MAX_LOG_LENGTH];
} LogEntry;

// Array to hold intrusion detection log entries
LogEntry intrusionLog[MAX_ENTRIES];
int logCount = 0;

// Function to log an entry into the system
void logEntry(const char *message) {
    if (logCount < MAX_ENTRIES) {
        intrusionLog[logCount].timestamp = time(NULL);
        strncpy(intrusionLog[logCount].log, message, MAX_LOG_LENGTH - 1);
        intrusionLog[logCount].log[MAX_LOG_LENGTH - 1] = '\0'; // Ensure null-termination
        logCount++;
    } else {
        printf("Log limit reached, please reset the log!\n");
    }
}

// Function to display the log
void displayLog() {
    printf("Intrusion Detection Log:\n");
    for (int i = 0; i < logCount; i++) {
        char timeString[26];
        struct tm* tm_info;
        tm_info = localtime(&intrusionLog[i].timestamp);
        strftime(timeString, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] %s\n", timeString, intrusionLog[i].log);
    }
}

// Simple function simulating an intrusion detection check
void checkForIntrusions() {
    // Simulate checking for suspicious activity
    // In a real application, this would inspect a network or log
    // Here we use a random number to simulate various conditions
    int condition = rand() % 10;
    if (condition < 3) { // Representing a suspicious activity
        logEntry("Suspicious activity detected on the server!");
    } else if (condition < 6) { // Normal activity
        logEntry("Regular server activity observed.");
    } else {
        logEntry("No unusual activity detected.");
    }
}

// Main function where the program starts
int main() {
    srand(time(NULL)); // Initialize random seed for intrusion simulation

    printf("Welcome to the Intrusion Detection System.\n");

    // Run for a fixed number of checks
    for (int i = 0; i < 10; i++) {
        checkForIntrusions();
        sleep(1); // Simulate time delay for each check
    }

    // Display the collected logs
    displayLog();

    return 0;
}