//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 2048

typedef struct {
    char date[20];
    char time[8];
    char ip[16];
    char method[8];
    char url[2048];
    int status_code;
} log_entry;

int num_entries = 0;
log_entry log_entries[MAX_LOG_ENTRIES];

void add_log_entry(const char *date, const char *time, const char *ip, const char *method, const char *url, int status_code) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full\n");
        return;
    }
    strncpy(log_entries[num_entries].date, date, 20);
    strncpy(log_entries[num_entries].time, time, 8);
    strncpy(log_entries[num_entries].ip, ip, 16);
    strncpy(log_entries[num_entries].method, method, 8);
    strncpy(log_entries[num_entries].url, url, MAX_LOG_ENTRY_LENGTH);
    log_entries[num_entries].status_code = status_code;
    num_entries++;
}

void print_log_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid log entry index\n");
        return;
    }
    printf("Date: %s\n", log_entries[index].date);
    printf("Time: %s\n", log_entries[index].time);
    printf("IP: %s\n", log_entries[index].ip);
    printf("Method: %s\n", log_entries[index].method);
    printf("URL: %s\n", log_entries[index].url);
    printf("Status Code: %d\n\n", log_entries[index].status_code);
}

void print_log() {
    for (int i = 0; i < num_entries; i++) {
        print_log_entry(i);
    }
}

int main() {
    add_log_entry("2022-01-01", "12:00:00", "192.168.1.1", "GET", "/index.html", 200);
    add_log_entry("2022-01-01", "12:01:00", "192.168.1.2", "POST", "/login.php", 401);
    add_log_entry("2022-01-01", "12:02:00", "192.168.1.3", "PUT", "/settings.php", 403);
    print_log();
    return 0;
}