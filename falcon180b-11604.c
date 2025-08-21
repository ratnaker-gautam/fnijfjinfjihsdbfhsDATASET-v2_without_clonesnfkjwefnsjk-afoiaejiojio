//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 512

struct log_entry {
    char ip[16];
    char method[10];
    char url[1024];
    char user_agent[512];
    time_t timestamp;
};

int log_count = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void add_log_entry(char *ip, char *method, char *url, char *user_agent) {
    strncpy(log[log_count].ip, ip, 16);
    strncpy(log[log_count].method, method, 10);
    strncpy(log[log_count].url, url, 1024);
    strncpy(log[log_count].user_agent, user_agent, 512);
    log[log_count].timestamp = time(NULL);
    log_count++;
}

int main() {
    FILE *logfile = fopen("access.log", "r");
    if (logfile == NULL) {
        printf("Error: Unable to open access.log\n");
        exit(1);
    }

    char line[MAX_LOG_ENTRY_LENGTH];
    while (fgets(line, MAX_LOG_ENTRY_LENGTH, logfile)!= NULL) {
        char *ip = strtok(line, " ");
        char *method = strtok(NULL, " ");
        char *url = strtok(NULL, " ");
        char *user_agent = strtok(NULL, "\r\n");

        if (ip == NULL || method == NULL || url == NULL || user_agent == NULL) {
            continue;
        }

        add_log_entry(ip, method, url, user_agent);
    }

    fclose(logfile);

    printf("Total log entries: %d\n", log_count);

    for (int i = 0; i < log_count; i++) {
        printf("IP: %s\n", log[i].ip);
        printf("Method: %s\n", log[i].method);
        printf("URL: %s\n", log[i].url);
        printf("User-Agent: %s\n", log[i].user_agent);
        printf("Timestamp: %ld\n\n", log[i].timestamp);
    }

    return 0;
}