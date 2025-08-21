//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip[16];
    char date[20];
    char time[20];
    char request[512];
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(char* ip, char* request) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Log is full, cannot add entry.\n");
        return;
    }

    strcpy(log[num_entries].ip, ip);
    strcpy(log[num_entries].request, request);

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(log[num_entries].date, 20, "%Y-%m-%d", tm);
    strftime(log[num_entries].time, 20, "%H:%M:%S", tm);

    num_entries++;
}

void print_log() {
    printf("Log:\n");
    printf("--------------------\n");
    printf("IP\tDate\tTime\tRequest\n");
    printf("--------------------\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%-15s %-20s %-20s %s\n", log[i].ip, log[i].date, log[i].time, log[i].request);
    }
}

void clear_log() {
    num_entries = 0;
}

int main() {
    add_log_entry("192.168.0.1", "GET /index.html HTTP/1.1");
    add_log_entry("192.168.0.2", "POST /login.php HTTP/1.1");
    print_log();
    clear_log();
    print_log();

    return 0;
}