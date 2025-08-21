//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 100
#define MAX_ENTRY_SIZE 100

typedef struct {
    char ip[16];
    char date[20];
    char request[100];
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(char* ip, char* date, char* request) {
    strcpy(log[num_entries].ip, ip);
    strcpy(log[num_entries].date, date);
    strcpy(log[num_entries].request, request);
    num_entries++;
    if (num_entries == MAX_LOG_ENTRIES) {
        num_entries = 0;
    }
}

void print_log() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s - %s - %s\n", log[i].ip, log[i].date, log[i].request);
    }
}

void analyze_log() {
    int i;
    char* keyword = "admin";
    for (i = 0; i < num_entries; i++) {
        if (strstr(log[i].request, keyword)) {
            printf("Potential intrusion detected at %s\n", log[i].date);
        }
    }
}

int main() {
    add_log_entry("192.168.1.1", "2021-01-01 12:00:00", "GET /admin/login.php");
    add_log_entry("192.168.1.2", "2021-01-01 12:05:00", "POST /admin/settings.php");
    add_log_entry("192.168.1.3", "2021-01-01 12:10:00", "GET /admin/logout.php");
    analyze_log();
    print_log();
    return 0;
}