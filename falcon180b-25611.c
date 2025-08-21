//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 1000
#define MAX_LOG_LINE_LENGTH 2048

struct log_entry {
    char ip[16];
    char method[8];
    char url[512];
    char user_agent[512];
};

struct log_line {
    time_t timestamp;
    struct log_entry entry;
};

int main() {
    FILE *log_file;
    char log_line[MAX_LOG_LINE_LENGTH];
    struct log_line log_entries[MAX_LOG_LINES];
    int num_entries = 0;

    log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error: could not open access.log\n");
        exit(1);
    }

    while (fgets(log_line, MAX_LOG_LINE_LENGTH, log_file)!= NULL) {
        struct log_entry entry;
        sscanf(log_line, "%15s %7s %512s %512s", entry.ip, entry.method, entry.url, entry.user_agent);
        log_entries[num_entries].timestamp = time(NULL);
        strcpy(log_entries[num_entries].entry.ip, entry.ip);
        strcpy(log_entries[num_entries].entry.method, entry.method);
        strcpy(log_entries[num_entries].entry.url, entry.url);
        strcpy(log_entries[num_entries].entry.user_agent, entry.user_agent);
        num_entries++;
    }

    fclose(log_file);

    printf("Number of log entries: %d\n", num_entries);

    for (int i = 0; i < num_entries; i++) {
        printf("Timestamp: %ld\n", log_entries[i].timestamp);
        printf("IP: %s\n", log_entries[i].entry.ip);
        printf("Method: %s\n", log_entries[i].entry.method);
        printf("URL: %s\n", log_entries[i].entry.url);
        printf("User agent: %s\n", log_entries[i].entry.user_agent);
        printf("\n");
    }

    return 0;
}