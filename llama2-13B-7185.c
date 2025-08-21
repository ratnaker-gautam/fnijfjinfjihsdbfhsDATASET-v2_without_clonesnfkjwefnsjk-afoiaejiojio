//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LENGTH 1024
#define MAX_LINE_LENGTH 256

struct log_entry {
    char date[20];
    char time[20];
    char message[MAX_LINE_LENGTH];
};

int main(void) {
    struct log_entry logs[10];
    int i = 0;

    // Initialize log array
    for (i = 0; i < 10; i++) {
        logs[i].date[0] = '\0';
        logs[i].time[0] = '\0';
        logs[i].message[0] = '\0';
    }

    // Read log file
    FILE *log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        printf("Error: unable to open log file\n");
        return 1;
    }

    // Loop through log file
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, log_file)) {
        // Check for empty lines
        if (strcmp(line, "\n") == 0) {
            continue;
        }

        // Parse date and time
        char *date_ptr = strtok(line, " ");
        char *time_ptr = strtok(NULL, " ");
        strcpy(logs[i].date, date_ptr);
        strcpy(logs[i].time, time_ptr);

        // Parse message
        char *message_ptr = strtok(NULL, "\n");
        strcpy(logs[i].message, message_ptr);

        // Increment index
        i++;
    }

    // Print log entries
    for (i = 0; i < 10; i++) {
        printf("Log Entry %d:\n", i + 1);
        printf("Date: %s\n", logs[i].date);
        printf("Time: %s\n", logs[i].time);
        printf("Message: %s\n", logs[i].message);
    }

    // Close log file
    fclose(log_file);

    return 0;
}