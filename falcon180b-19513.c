//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_FILE "intrusion_detection.log"

typedef struct {
    time_t timestamp;
    char ip[16];
    char request[100];
} LogEntry;

int main() {
    FILE *log_file;
    LogEntry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;
    time_t current_time;
    char *line;
    size_t line_size = 0;
    ssize_t bytes_read;
    char request[100];

    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while ((bytes_read = getline(&line, &line_size, stdin))!= -1) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Log file is full. Please clear some entries.\n");
            break;
        }

        time(&current_time);
        strncpy(log_entries[num_entries].ip, "192.168.1.1", 16); // Replace with actual IP address
        strncpy(log_entries[num_entries].request, line, 100);
        log_entries[num_entries].timestamp = current_time;
        num_entries++;
    }

    fclose(log_file);

    // Check for intrusion attempts
    for (int i = 0; i < num_entries; i++) {
        if (strstr(log_entries[i].request, "admin")!= NULL) {
            printf("Intrusion attempt detected at %s\n", ctime(&log_entries[i].timestamp));
        }
    }

    return 0;
}