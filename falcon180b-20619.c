//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_ENTRY_SIZE 64

typedef struct {
    char ip[16];
    char method[8];
    char url[64];
    char user_agent[128];
} log_entry_t;

int log_entries = 0;
log_entry_t log[MAX_LOG_ENTRIES];

void add_log_entry(char* ip, char* method, char* url, char* user_agent) {
    if (log_entries >= MAX_LOG_ENTRIES) {
        printf("Log is full. Cannot add more entries.\n");
        return;
    }

    strncpy(log[log_entries].ip, ip, 16);
    strncpy(log[log_entries].method, method, 8);
    strncpy(log[log_entries].url, url, 64);
    strncpy(log[log_entries].user_agent, user_agent, 128);

    log_entries++;
}

void print_log_entry(int index) {
    if (index >= 0 && index < log_entries) {
        printf("IP: %s\n", log[index].ip);
        printf("Method: %s\n", log[index].method);
        printf("URL: %s\n", log[index].url);
        printf("User Agent: %s\n\n", log[index].user_agent);
    } else {
        printf("Invalid log entry index.\n");
    }
}

void print_log() {
    for (int i = 0; i < log_entries; i++) {
        print_log_entry(i);
    }
}

int main() {
    add_log_entry("192.168.1.1", "GET", "/index.html", "Mozilla/5.0");
    add_log_entry("192.168.1.2", "POST", "/login.php", "Chrome/80.0");

    print_log();

    return 0;
}