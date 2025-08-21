//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LINE_LENGTH 1024

// Structure to hold a log entry
typedef struct log_entry {
    time_t timestamp;
    char *message;
} log_entry;

// Function to read a log file and store the entries in an array
log_entry *read_log_file(const char *filename, int *num_entries) {
    // Open the log file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening log file");
        return NULL;
    }

    // Get the number of entries in the log file
    *num_entries = 0;
    char line[MAX_LOG_LINE_LENGTH];
    while (fgets(line, MAX_LOG_LINE_LENGTH, fp) != NULL) {
        (*num_entries)++;
    }

    // Rewind the file pointer to the beginning of the file
    rewind(fp);

    // Allocate memory for the array of log entries
    log_entry *entries = malloc(*num_entries * sizeof(log_entry));
    if (entries == NULL) {
        perror("Error allocating memory for log entries");
        fclose(fp);
        return NULL;
    }

    // Read the log entries from the file
    int i = 0;
    while (fgets(line, MAX_LOG_LINE_LENGTH, fp) != NULL) {
        // Parse the log entry
        char *timestamp_str = strtok(line, " ");
        char *message = strtok(NULL, "\n");

        // Convert the timestamp to a time_t value
        time_t timestamp = 0;
        sscanf(timestamp_str, "%ld", &timestamp);

        // Store the log entry in the array
        entries[i].timestamp = timestamp;
        entries[i].message = strdup(message);

        i++;
    }

    // Close the log file
    fclose(fp);

    return entries;
}

// Function to print a log entry
void print_log_entry(log_entry *entry) {
    // Convert the timestamp to a human-readable format
    char *timestamp_str = ctime(&entry->timestamp);

    // Print the log entry
    printf("%s: %s", timestamp_str, entry->message);
}

// Function to search a log file for a specific message
int search_log_file(log_entry *entries, int num_entries, const char *message) {
    // Iterate over the log entries
    for (int i = 0; i < num_entries; i++) {
        // Check if the log entry contains the specified message
        if (strstr(entries[i].message, message) != NULL) {
            // Print the log entry
            print_log_entry(&entries[i]);

            return 1;
        }
    }

    // The message was not found in the log file
    return 0;
}

// Function to free the memory allocated for the log entries
void free_log_entries(log_entry *entries, int num_entries) {
    // Free the memory allocated for each log entry message
    for (int i = 0; i < num_entries; i++) {
        free(entries[i].message);
    }

    // Free the memory allocated for the array of log entries
    free(entries);
}

int main(int argc, char *argv[]) {
    // Check if the user specified a log file
    if (argc < 2) {
        printf("Usage: %s <log file>\n", argv[0]);
        return 1;
    }

    // Read the log file
    int num_entries;
    log_entry *entries = read_log_file(argv[1], &num_entries);
    if (entries == NULL) {
        return 1;
    }

    // Search the log file for the specified message
    if (search_log_file(entries, num_entries, "Error") == 0) {
        printf("No errors found in the log file.\n");
    }

    // Free the memory allocated for the log entries
    free_log_entries(entries, num_entries);

    return 0;
}