//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

// Define the maximum size of a single log entry
#define MAX_LOG_ENTRY_SIZE 1024

// Define the maximum number of log entries to store in memory
#define MAX_LOG_ENTRIES 1000

// Define the file path to the log file
#define LOG_FILE_PATH "/var/log/messages"

// Create a struct to represent a single log entry
typedef struct log_entry {
    time_t timestamp;
    char *message;
} log_entry;

// Create a struct to represent the entire log
typedef struct log {
    int num_entries;
    log_entry entries[MAX_LOG_ENTRIES];
} log;

// Create a global variable to store the log
log *g_log = NULL;

// Function to initialize the log
void log_init() {
    // Allocate memory for the log
    g_log = malloc(sizeof(log));
    if (g_log == NULL) {
        perror("malloc");
        exit(1);
    }

    // Initialize the log
    g_log->num_entries = 0;
    for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
        g_log->entries[i].timestamp = 0;
        g_log->entries[i].message = NULL;
    }
}

// Function to add a new log entry to the log
void log_add_entry(time_t timestamp, char *message) {
    // Check if the log is full
    if (g_log->num_entries == MAX_LOG_ENTRIES) {
        // Remove the oldest log entry
        free(g_log->entries[0].message);
        for (int i = 1; i < MAX_LOG_ENTRIES; i++) {
            g_log->entries[i - 1] = g_log->entries[i];
        }
        g_log->num_entries--;
    }

    // Add the new log entry
    g_log->entries[g_log->num_entries].timestamp = timestamp;
    g_log->entries[g_log->num_entries].message = strdup(message);
    g_log->num_entries++;
}

// Function to read the log file and add the log entries to the log
void log_read_file() {
    // Open the log file
    int fd = open(LOG_FILE_PATH, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Read the log file line by line
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    while ((nread = getline(&line, &len, fd)) != -1) {
        // Parse the log entry
        time_t timestamp = time(NULL);
        char *message = malloc(MAX_LOG_ENTRY_SIZE);
        if (message == NULL) {
            perror("malloc");
            exit(1);
        }
        sscanf(line, "%ld %s", &timestamp, message);

        // Add the log entry to the log
        log_add_entry(timestamp, message);

        // Free the memory allocated for the line
        free(line);
    }

    // Close the log file
    close(fd);
}

// Function to print the log
void log_print() {
    // Print the log entries
    for (int i = 0; i < g_log->num_entries; i++) {
        printf("%ld %s\n", g_log->entries[i].timestamp, g_log->entries[i].message);
    }
}

// Function to free the memory allocated for the log
void log_free() {
    // Free the memory allocated for the log entries
    for (int i = 0; i < g_log->num_entries; i++) {
        free(g_log->entries[i].message);
    }

    // Free the memory allocated for the log
    free(g_log);
}

// Main function
int main() {
    // Initialize the log
    log_init();

    // Read the log file
    log_read_file();

    // Print the log
    log_print();

    // Free the memory allocated for the log
    log_free();

    return 0;
}