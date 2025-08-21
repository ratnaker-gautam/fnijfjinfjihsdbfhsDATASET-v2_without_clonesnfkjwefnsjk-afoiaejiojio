//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
} log_entry;

int main() {
    // Initialize the log file
    FILE *log_file = fopen("log.txt", "w");
    if (log_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Generate some random log entries
    srand(time(NULL));
    for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
        log_entry entry;
        entry.timestamp = time(NULL);
        int message_length = rand() % MAX_LOG_ENTRY_LENGTH;
        for (int j = 0; j < message_length; j++) {
            entry.message[j] = 'a' + (rand() % 26);
        }
        entry.message[message_length] = '\0';

        // Write the log entry to the file
        fprintf(log_file, "%ld %s\n", entry.timestamp, entry.message);
    }

    // Close the log file
    fclose(log_file);

    // Open the log file for reading
    log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Parse the log file and print the entries
    char line[MAX_LOG_ENTRY_LENGTH];
    while (fgets(line, MAX_LOG_ENTRY_LENGTH, log_file) != NULL) {
        log_entry entry;
        sscanf(line, "%ld %s", &entry.timestamp, entry.message);
        printf("%ld %s\n", entry.timestamp, entry.message);
    }

    // Close the log file
    fclose(log_file);

    return EXIT_SUCCESS;
}