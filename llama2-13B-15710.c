//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_LEN 1024
#define MAX_LINE_LEN 256

struct log_entry {
    char timestamp[20];
    char client_ip[16];
    char client_agent[64];
    char request_method[64];
    char request_uri[64];
    int response_code;
    char response_reason[64];
};

void log_analysis(const char *log_file) {
    FILE *log_fp = fopen(log_file, "r");
    if (!log_fp) {
        perror("Failed to open log file");
        return;
    }

    char line[MAX_LINE_LEN];
    struct log_entry current_entry;

    while (fgets(line, MAX_LINE_LEN, log_fp)) {
        // Parse the log line
        if (sscanf(line, "%[^ ] %[^ ] %[^ ] %d %[^ ]",
                   current_entry.timestamp, current_entry.client_ip,
                   current_entry.client_agent, current_entry.request_method,
                   &current_entry.response_code, current_entry.response_reason)
               != 6) {
            fprintf(stderr, "Invalid log line: %s\n", line);
            continue;
        }

        // Print the log entry
        printf("[%s] %s %s %s %d %s\n", current_entry.timestamp,
               current_entry.client_ip, current_entry.client_agent,
               current_entry.request_method, current_entry.response_code,
               current_entry.response_reason);
    }

    fclose(log_fp);
}

int main() {
    log_analysis("access.log");
    return 0;
}