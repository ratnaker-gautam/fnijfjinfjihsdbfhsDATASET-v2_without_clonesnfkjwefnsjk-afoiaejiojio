//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_SIZE 1024

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
};

int main() {
    FILE *log_file;
    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;
    char buffer[MAX_LOG_ENTRY_SIZE];
    time_t current_time;

    // Open the log file for reading
    log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error opening log file\n");
        return 1;
    }

    // Read the log entries from the file
    while (fgets(buffer, MAX_LOG_ENTRY_SIZE, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Log file is too large\n");
            fclose(log_file);
            return 1;
        }

        // Parse the log entry
        struct log_entry *entry = &log_entries[num_entries];
        entry->timestamp = strtol(buffer, NULL, 10);
        strcpy(entry->message, &buffer[11]);
        num_entries++;
    }

    // Close the log file
    fclose(log_file);

    // Check for suspicious activity
    current_time = time(NULL);
    if (current_time - log_entries[0].timestamp > 60) {
        printf("Suspicious activity detected at %s\n", ctime(&log_entries[0].timestamp));
    }

    // Print the log entries
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&log_entries[i].timestamp), log_entries[i].message);
    }

    return 0;
}