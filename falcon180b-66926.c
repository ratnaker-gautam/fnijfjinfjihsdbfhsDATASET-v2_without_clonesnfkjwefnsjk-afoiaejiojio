//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_SIZE 100000
#define MAX_LOG_ENTRIES 10000
#define MAX_ENTRY_SIZE 1024

typedef struct {
    char *ip;
    char *date;
    char *time;
    char *action;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int log_size = 0;

void add_log_entry(char *ip, char *date, char *time, char *action) {
    if (log_size >= MAX_LOG_SIZE) {
        log_size = 0;
    }

    strcpy(log_entries[log_size].ip, ip);
    strcpy(log_entries[log_size].date, date);
    strcpy(log_entries[log_size].time, time);
    strcpy(log_entries[log_size].action, action);

    log_size++;
}

void print_log_entries() {
    for (int i = 0; i < log_size; i++) {
        printf("%s | %s | %s | %s\n", log_entries[i].ip, log_entries[i].date, log_entries[i].time, log_entries[i].action);
    }
}

int main() {
    system("clear");

    printf("Intrusion Detection System\n\n");

    while (1) {
        char input[MAX_ENTRY_SIZE];
        printf("Enter a log entry (ip date time action): ");
        fgets(input, MAX_ENTRY_SIZE, stdin);

        char *ip = strtok(input, " ");
        char *date = strtok(NULL, " ");
        char *time = strtok(NULL, " ");
        char *action = strtok(NULL, " ");

        if (ip == NULL || date == NULL || time == NULL || action == NULL) {
            printf("Invalid log entry\n");
            continue;
        }

        add_log_entry(ip, date, time, action);
    }

    return 0;
}