//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

typedef struct {
    char *ip;
    char *date;
    char *method;
    char *url;
    char *status;
} log_entry_t;

int parse_log_entry(char *line, log_entry_t *entry) {
    char *token;
    int num_tokens = 0;

    // Extract IP address
    token = strtok(line, " ");
    if (token == NULL) {
        return 0;
    }
    entry->ip = strdup(token);
    num_tokens++;

    // Extract date and time
    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    entry->date = strdup(token);
    num_tokens++;

    // Extract HTTP method
    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    entry->method = strdup(token);
    num_tokens++;

    // Extract requested URL
    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    entry->url = strdup(token);
    num_tokens++;

    // Extract HTTP status code
    token = strtok(NULL, "\n");
    if (token == NULL) {
        return 0;
    }
    entry->status = strdup(token);
    num_tokens++;

    return num_tokens;
}

void print_log_entry(log_entry_t *entry) {
    printf("IP: %s\n", entry->ip);
    printf("Date: %s\n", entry->date);
    printf("Method: %s\n", entry->method);
    printf("URL: %s\n", entry->url);
    printf("Status: %s\n\n", entry->status);
}

int main() {
    FILE *logfile;
    char logline[MAX_LINE_LEN];
    log_entry_t entry;

    logfile = fopen("access.log", "r");
    if (logfile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    while (fgets(logline, MAX_LINE_LEN, logfile)!= NULL) {
        int num_tokens = parse_log_entry(logline, &entry);
        if (num_tokens == 5) {
            print_log_entry(&entry);
        } else {
            printf("Error: Invalid log entry.\n");
        }
    }

    fclose(logfile);
    return 0;
}