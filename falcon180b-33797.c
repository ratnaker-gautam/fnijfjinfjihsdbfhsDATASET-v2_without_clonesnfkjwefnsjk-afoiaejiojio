//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char method[10];
    char url[1024];
    char user_agent[1024];
    int status_code;
    time_t timestamp;
} log_entry;

int num_log_entries = 0;
log_entry log[MAX_LOG_ENTRIES];

void add_log_entry(const char *ip, const char *method, const char *url, const char *user_agent, int status_code) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("ERROR: log is full, cannot add more entries.\n");
        return;
    }

    strncpy(log[num_log_entries].ip, ip, 16);
    strncpy(log[num_log_entries].method, method, 10);
    strncpy(log[num_log_entries].url, url, MAX_LOG_ENTRY_LENGTH);
    strncpy(log[num_log_entries].user_agent, user_agent, MAX_LOG_ENTRY_LENGTH);
    log[num_log_entries].status_code = status_code;
    log[num_log_entries].timestamp = time(NULL);

    num_log_entries++;
}

void print_log_entry(int index) {
    if (index < 0 || index >= num_log_entries) {
        printf("ERROR: invalid log index.\n");
        return;
    }

    printf("IP: %s\n", log[index].ip);
    printf("Method: %s\n", log[index].method);
    printf("URL: %s\n", log[index].url);
    printf("User Agent: %s\n", log[index].user_agent);
    printf("Status Code: %d\n", log[index].status_code);
    printf("Timestamp: %s\n\n", ctime(&log[index].timestamp));
}

void print_log() {
    for (int i = 0; i < num_log_entries; i++) {
        print_log_entry(i);
    }
}

int main() {
    add_log_entry("192.168.0.1", "GET", "/index.html", "Mozilla/5.0", 200);
    add_log_entry("192.168.0.2", "POST", "/login.php", "Chrome/10.0", 401);
    add_log_entry("192.168.0.3", "PUT", "/data.json", "Safari/9.0", 403);

    print_log();

    return 0;
}