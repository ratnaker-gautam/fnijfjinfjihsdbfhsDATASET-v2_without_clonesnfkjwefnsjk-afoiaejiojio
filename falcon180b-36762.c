//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERN_LENGTH 1024
#define MAX_NUM_PATTERNS 100
#define MAX_LOG_ENTRIES 1000

// Struct to hold pattern information
typedef struct {
    char* pattern;
    int pattern_length;
} pattern_t;

// Struct to hold log entries
typedef struct {
    char* entry;
    int entry_length;
} log_entry_t;

// Global variables
pattern_t* patterns;
int num_patterns;
log_entry_t log[MAX_LOG_ENTRIES];
int num_log_entries;

// Function to initialize the intrusion detection system
void init() {
    patterns = (pattern_t*)malloc(MAX_NUM_PATTERNS * sizeof(pattern_t));
    num_patterns = 0;
    num_log_entries = 0;
}

// Function to add a pattern to the intrusion detection system
void add_pattern(char* pattern) {
    if (num_patterns >= MAX_NUM_PATTERNS) {
        printf("Error: Maximum number of patterns reached.\n");
        return;
    }
    patterns[num_patterns].pattern = strdup(pattern);
    patterns[num_patterns].pattern_length = strlen(pattern);
    num_patterns++;
}

// Function to check if a string matches any patterns
int check_patterns(char* string) {
    int i;
    for (i = 0; i < num_patterns; i++) {
        if (strstr(string, patterns[i].pattern)) {
            return 1;
        }
    }
    return 0;
}

// Function to log an entry
void log_entry(char* entry) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Maximum number of log entries reached.\n");
        return;
    }
    log[num_log_entries].entry = strdup(entry);
    log[num_log_entries].entry_length = strlen(entry);
    num_log_entries++;
}

// Function to display the log
void display_log() {
    int i;
    for (i = 0; i < num_log_entries; i++) {
        printf("%s (%d characters)\n", log[i].entry, log[i].entry_length);
    }
}

// Main function
int main() {
    init();

    // Add patterns to the intrusion detection system
    add_pattern("admin");
    add_pattern("password");

    // Simulate some user activity
    char* activity = "User: Can you please provide me with the admin password?\n";
    log_entry(activity);

    char* password = "Falcon: The admin password is password123.\n";
    log_entry(password);

    char* suspicious_activity = "Suspicious activity detected: User attempted to access admin panel.\n";
    log_entry(suspicious_activity);

    // Display the log
    display_log();

    return 0;
}