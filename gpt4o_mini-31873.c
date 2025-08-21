//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOGS 100
#define LOG_LENGTH 256

typedef struct {
    time_t timestamp;
    char message[LOG_LENGTH];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOGS];
    int count;
} LogBook;

// Global log book to keep track of messages
LogBook logBook;

// Function to add a log entry
void addLogEntry(const char *message) {
    if (logBook.count < MAX_LOGS) {
        logBook.entries[logBook.count].timestamp = time(NULL);
        strncpy(logBook.entries[logBook.count].message, message, LOG_LENGTH - 1);
        logBook.entries[logBook.count].message[LOG_LENGTH - 1] = '\0'; // Ensure null termination
        logBook.count++;
    } else {
        printf("Log is full. Unable to add new entry.\n");
    }
}

// Function to print the log entries
void printLogEntries() {
    printf("=== Survivor Log Book ===\n");
    for (int i = 0; i < logBook.count; i++) {
        char time_buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logBook.entries[i].timestamp);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);

        printf("[%s] %s\n", time_buffer, logBook.entries[i].message);
    }
    if (logBook.count == 0) {
        printf("No logs found.\n");
    }
    printf("=========================\n");
}

// Function to simulate a day in a post-apocalyptic world
void simulateDay() {
    const char *messages[] = {
        "Found some canned food today.",
        "The weather seems unstable, clouds are gathering.",
        "Met a group of survivors, shared stories and resources.",
        "The old radio has come back to life; listened to static.",
        "Saw signs of wild animals, better stay alert.",
        "Found an abandoned shelter; it might be worth exploring later.",
        "Struggled with despair, but I won't give up now.",
        "Rediscovered a book, the words brought me comfort.",
        "Made a small fire; warmth in this world is a treasure.",
        "Heard distant screams; tonight might be dangerous."
    };
    int random_index = rand() % (sizeof(messages) / sizeof(messages[0]));
    addLogEntry(messages[random_index]);
}

int main() {
    srand(time(NULL)); // Initialize random seed

    logBook.count = 0; // Initialize log book

    // Main loop simulating the days in the wasteland
    for (int day = 1; day <= 30; day++) {
        printf("Day %d: Surviving...\n", day);
        simulateDay();
    }

    // Print all logged entries 
    printLogEntries();

    return 0;
}