//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 512

typedef struct {
    char ip[16];
    char date_time[32];
    char request[MAX_LOG_ENTRY_LENGTH];
} log_entry;

int num_log_entries = 0;
log_entry log_entries[MAX_LOG_ENTRIES];

void add_log_entry(char* ip, char* date_time, char* request) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full.\n");
        return;
    }

    strcpy(log_entries[num_log_entries].ip, ip);
    strcpy(log_entries[num_log_entries].date_time, date_time);
    strcpy(log_entries[num_log_entries].request, request);

    num_log_entries++;
}

void print_log() {
    if (num_log_entries == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    printf("IP\tDate/Time\tRequest\n");

    for (int i = 0; i < num_log_entries; i++) {
        printf("%s\t%s\t%s\n", log_entries[i].ip, log_entries[i].date_time, log_entries[i].request);
    }
}

void search_log(char* search_string) {
    if (num_log_entries == 0) {
        printf("Log is empty.\n");
        return;
    }

    int matches = 0;

    for (int i = 0; i < num_log_entries; i++) {
        if (strstr(log_entries[i].request, search_string)) {
            printf("%s\t%s\t%s\n", log_entries[i].ip, log_entries[i].date_time, log_entries[i].request);
            matches++;
        }
    }

    if (matches == 0) {
        printf("No matches found.\n");
    }
}

int main() {
    add_log_entry("192.168.1.1", "2022-01-01 12:00:00", "GET /index.html");
    add_log_entry("192.168.1.2", "2022-01-01 12:05:00", "POST /login.php");
    add_log_entry("192.168.1.3", "2022-01-01 12:10:00", "GET /about.html");

    print_log();

    search_log("login");

    return 0;
}