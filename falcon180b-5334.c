//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char *ip_address;
    char *user_agent;
    int request_count;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void add_log_entry(char *ip_address, char *user_agent) {
    int i;
    for (i = 0; i < num_log_entries; i++) {
        if (strcmp(log_entries[i].ip_address, ip_address) == 0) {
            log_entries[i].request_count++;
            return;
        }
    }
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: log is full\n");
        return;
    }
    log_entries[num_log_entries].ip_address = strdup(ip_address);
    log_entries[num_log_entries].user_agent = strdup(user_agent);
    log_entries[num_log_entries].request_count = 1;
    num_log_entries++;
}

void print_log_entries() {
    int i;
    for (i = 0; i < num_log_entries; i++) {
        printf("%s (%d requests)\n", log_entries[i].ip_address, log_entries[i].request_count);
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *ip_address;
    char *user_agent;

    fp = fopen("access.log", "r");
    if (fp == NULL) {
        printf("Error: could not open log file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        ip_address = strtok(NULL, " ");
        if (ip_address == NULL) {
            continue;
        }
        user_agent = strtok(NULL, " ");
        if (user_agent == NULL) {
            continue;
        }
        add_log_entry(ip_address, user_agent);
    }

    fclose(fp);
    print_log_entries();

    return 0;
}