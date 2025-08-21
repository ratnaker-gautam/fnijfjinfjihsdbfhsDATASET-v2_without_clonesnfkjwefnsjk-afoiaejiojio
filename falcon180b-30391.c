//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char method[10];
    char url[256];
    char user_agent[512];
    int status_code;
    time_t timestamp;
} LogEntry;

int log_entries = 0;
LogEntry log[MAX_LOG_ENTRIES];

void log_request(char* ip, char* method, char* url, char* user_agent, int status_code) {
    if (log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    strcpy(log[log_entries].ip, ip);
    strcpy(log[log_entries].method, method);
    strcpy(log[log_entries].url, url);
    strcpy(log[log_entries].user_agent, user_agent);
    log[log_entries].status_code = status_code;
    log[log_entries].timestamp = time(NULL);

    log_entries++;
}

int main() {
    FILE* fp;
    char line[MAX_LOG_ENTRY_LENGTH];
    int i;

    fp = fopen("access.log", "r");
    if (fp == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_ENTRY_LENGTH, fp)!= NULL) {
        if (sscanf(line, "%s %s %s %s %d %*s", log[log_entries].ip, log[log_entries].method, log[log_entries].url, log[log_entries].user_agent, &log[log_entries].status_code)!= 5) {
            continue;
        }

        log_entries++;
        if (log_entries >= MAX_LOG_ENTRIES) {
            break;
        }
    }

    fclose(fp);

    for (i = 0; i < log_entries; i++) {
        printf("%s %s %s %s %d\n", log[i].ip, log[i].method, log[i].url, log[i].user_agent, log[i].status_code);
    }

    return 0;
}