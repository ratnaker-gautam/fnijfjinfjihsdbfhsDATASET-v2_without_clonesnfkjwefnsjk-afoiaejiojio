//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LENGTH 1024
#define MAX_LOG_FILES 10

struct log_entry {
    char timestamp[20];
    char client_ip[15];
    char request_method[10];
    char request_uri[50];
    int request_status;
    int request_size;
    char user_agent[50];
};

void parse_log_line(char *line, struct log_entry *entry) {
    // Parse timestamp
    strcpy(entry->timestamp, line);
    line += strcspn(line, " ");

    // Parse client IP
    strcpy(entry->client_ip, line);
    line += strcspn(line, " ");

    // Parse request method
    strcpy(entry->request_method, line);
    line += strcspn(line, " ");

    // Parse request URI
    strcpy(entry->request_uri, line);
    line += strcspn(line, " ");

    // Parse request status
    entry->request_status = atoi(line);
    line += strcspn(line, " ");

    // Parse request size
    entry->request_size = atoi(line);
    line += strcspn(line, " ");

    // Parse user agent
    strcpy(entry->user_agent, line);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    // Open log file
    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        perror("Error opening log file");
        return 2;
    }

    // Read log file line by line
    char line[1024];
    while (fgets(line, sizeof(line), log_file) != NULL) {
        struct log_entry entry;
        parse_log_line(line, &entry);

        // Print log entry
        printf("[%s] %s %s %d %d %s\n", entry.timestamp, entry.client_ip, entry.request_method, entry.request_status, entry.request_size, entry.user_agent);
    }

    // Close log file
    fclose(log_file);

    return 0;
}