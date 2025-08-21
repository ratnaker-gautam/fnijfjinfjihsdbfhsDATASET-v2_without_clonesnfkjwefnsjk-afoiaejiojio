//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINE_SIZE 1024

typedef struct {
    char ip[16];
    char method[10];
    char url[256];
    char user_agent[256];
    int status_code;
    int bytes_sent;
} LogEntry;

int parse_log_entry(char* log_line, LogEntry* entry) {
    char* token;
    int num_tokens = 0;

    token = strtok(log_line, " ");
    if (token == NULL) {
        return 0;
    }
    strncpy(entry->ip, token, sizeof(entry->ip));
    num_tokens++;

    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    strncpy(entry->method, token, sizeof(entry->method));
    num_tokens++;

    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    strncpy(entry->url, token, sizeof(entry->url));
    num_tokens++;

    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    strncpy(entry->user_agent, token, sizeof(entry->user_agent));
    num_tokens++;

    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    entry->status_code = atoi(token);
    num_tokens++;

    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    entry->bytes_sent = atoi(token);
    num_tokens++;

    if (num_tokens!= 6) {
        return 0;
    }

    return 1;
}

void print_log_entry(LogEntry* entry) {
    printf("IP: %s\n", entry->ip);
    printf("Method: %s\n", entry->method);
    printf("URL: %s\n", entry->url);
    printf("User Agent: %s\n", entry->user_agent);
    printf("Status Code: %d\n", entry->status_code);
    printf("Bytes Sent: %d\n", entry->bytes_sent);
    printf("\n");
}

int main(int argc, char** argv) {
    FILE* log_file;
    char log_line[MAX_LOG_LINE_SIZE];
    LogEntry entry;

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (fgets(log_line, MAX_LOG_LINE_SIZE, log_file)!= NULL) {
        if (parse_log_entry(log_line, &entry)) {
            print_log_entry(&entry);
        }
    }

    fclose(log_file);

    return 0;
}