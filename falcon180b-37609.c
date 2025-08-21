//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    time_t timestamp;
    char ip[16];
    char url[1024];
    int status_code;
} LogEntry;

int log_entries = 0;
LogEntry log[MAX_LOG_ENTRIES];

void log_request(const char *ip, const char *url, int status_code) {
    time_t now = time(NULL);
    if (log_entries >= MAX_LOG_ENTRIES) {
        log_entries = 0;
    }
    log[log_entries].timestamp = now;
    strncpy(log[log_entries].ip, ip, 16);
    strncpy(log[log_entries].url, url, MAX_LOG_ENTRY_LENGTH);
    log[log_entries].status_code = status_code;
    log_entries++;
}

void print_log() {
    printf("=== LOG ===\n");
    for (int i = 0; i < log_entries; i++) {
        time_t timestamp = log[i].timestamp;
        char timestamp_str[32];
        strftime(timestamp_str, 32, "%Y-%m-%d %H:%M:%S", localtime(&timestamp));
        printf("%s %s %s %d\n", timestamp_str, log[i].ip, log[i].url, log[i].status_code);
    }
}

int main() {
    log_entries = 0;
    while (1) {
        char buffer[1024];
        fgets(buffer, 1024, stdin);
        if (feof(stdin)) {
            break;
        }
        char *ip = strtok(buffer, " ");
        char *url = strtok(NULL, " ");
        int status_code = atoi(strtok(NULL, " "));
        log_request(ip, url, status_code);
    }
    print_log();
    return 0;
}