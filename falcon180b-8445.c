//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000

// Log entry structure
typedef struct {
    char ip[16];
    char request[1024];
    int response_code;
    time_t timestamp;
} LogEntry;

int main() {
    // Initialize log array
    LogEntry log[MAX_LOG_ENTRIES];
    int log_index = 0;

    // Initialize whitelist
    char whitelist[100][16];
    int whitelist_index = 0;

    // Read whitelist from file
    FILE *whitelist_file = fopen("whitelist.txt", "r");
    if (whitelist_file!= NULL) {
        char line[1024];
        while (fgets(line, sizeof(line), whitelist_file)!= NULL) {
            strcpy(whitelist[whitelist_index], line);
            whitelist_index++;
        }
        fclose(whitelist_file);
    }

    // Open log file for appending
    FILE *log_file = fopen("log.txt", "a");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    // Main loop
    while (1) {
        // Read line from log file
        char line[1024];
        if (fgets(line, sizeof(line), log_file) == NULL) {
            break;
        }

        // Parse log entry
        LogEntry entry;
        sscanf(line, "%s %s %d %ld", entry.ip, entry.request, &entry.response_code, &entry.timestamp);

        // Check if IP is whitelisted
        int i;
        for (i = 0; i < whitelist_index; i++) {
            if (strcmp(entry.ip, whitelist[i]) == 0) {
                break;
            }
        }
        if (i < whitelist_index) {
            continue;
        }

        // Check for suspicious activity
        if (entry.response_code == 404 || entry.response_code == 500) {
            // Log suspicious activity
            printf("Suspicious activity detected: %s %s\n", entry.ip, entry.request);

            // Add entry to log array
            if (log_index >= MAX_LOG_ENTRIES) {
                log_index = 0;
            }
            memcpy(&log[log_index], &entry, sizeof(LogEntry));
            log_index++;
        }
    }

    // Close log file
    fclose(log_file);

    return 0;
}