//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_LINE_LENGTH 256

typedef struct log_entry {
    char timestamp[20];
    char ip_address[16];
    char request[MAX_LINE_LENGTH];
    char response[MAX_LINE_LENGTH];
} log_entry_t;

int main(void) {
    log_entry_t logs[10];
    int i, j, k;
    char line[MAX_LINE_LENGTH];
    char timestamp[20];
    char ip_address[16];
    char request[MAX_LINE_LENGTH];
    char response[MAX_LINE_LENGTH];

    // Initialize log array
    for (i = 0; i < 10; i++) {
        logs[i].timestamp[0] = '\0';
        logs[i].ip_address[0] = '\0';
        logs[i].request[0] = '\0';
        logs[i].response[0] = '\0';
    }

    // Read log file
    FILE *log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        printf("Error: Unable to open log file\n");
        return 1;
    }

    // Parse log lines
    while (fgets(line, MAX_LINE_LENGTH, log_file) != NULL) {
        // Extract timestamp
        strcpy(timestamp, line);
        timestamp[strcspn(timestamp, "\n")] = '\0';

        // Extract IP address
        strcpy(ip_address, line);
        ip_address[strcspn(ip_address, "\n")] = '\0';

        // Extract request and response
        strcpy(request, line);
        request[strcspn(request, "\n")] = '\0';
        strcpy(response, line);
        response[strcspn(response, "\n")] = '\0';

        // Add log entry to array
        for (j = 0; j < 10; j++) {
            if (strcmp(logs[j].timestamp, timestamp) == 0) {
                break;
            }
        }
        if (j == 10) {
            // Log array is full, overwrite oldest entry
            for (k = 0; k < 10; k++) {
                if (k == 0) {
                    logs[k].timestamp[0] = '\0';
                    logs[k].ip_address[0] = '\0';
                    logs[k].request[0] = '\0';
                    logs[k].response[0] = '\0';
                } else {
                    logs[k].timestamp[0] = logs[k-1].timestamp[0];
                    logs[k].ip_address[0] = logs[k-1].ip_address[0];
                    logs[k].request[0] = logs[k-1].request[0];
                    logs[k].response[0] = logs[k-1].response[0];
                }
            }
            logs[j].timestamp[0] = timestamp[0];
            logs[j].ip_address[0] = ip_address[0];
            logs[j].request[0] = request[0];
            logs[j].response[0] = response[0];
        } else {
            logs[j] = (log_entry_t) { .timestamp = timestamp, .ip_address = ip_address, .request = request, .response = response };
        }
    }

    // Print log analysis
    for (i = 0; i < 10; i++) {
        printf("%d. %s %s %s %s\n", i + 1, logs[i].timestamp, logs[i].ip_address, logs[i].request, logs[i].response);
    }

    return 0;
}