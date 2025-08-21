//Falcon-180B DATASET v1.0 Category: System event logger ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000

struct log_entry {
    time_t timestamp;
    char message[100];
};

int main() {
    FILE *log_file;
    struct log_entry log[MAX_LOG_SIZE];
    int log_index = 0;

    // Open the log file
    log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Could not open log file.\n");
        return 1;
    }

    // Write the header to the log file
    fprintf(log_file, "Timestamp\tMessage\n");

    // Main loop
    while (1) {
        printf("Enter a message to log (or type 'quit' to exit): ");
        fgets(log[log_index].message, sizeof(log[log_index].message), stdin);

        // Check if the user wants to quit
        if (strcmp(log[log_index].message, "quit") == 0) {
            break;
        }

        // Get the current timestamp
        time_t now = time(NULL);
        strftime(log[log_index].message, sizeof(log[log_index].message), "%Y-%m-%d %H:%M:%S", localtime(&now));

        // Write the log entry to the file
        fprintf(log_file, "%s\t%s\n", log[log_index].message, log[log_index].message);

        // Increment the log index
        log_index++;

        // Check if we need to wrap around
        if (log_index == MAX_LOG_SIZE) {
            log_index = 0;
        }
    }

    // Close the log file
    fclose(log_file);

    return 0;
}