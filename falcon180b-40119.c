//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char method[8];
    char url[512];
    char user_agent[512];
    time_t timestamp;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_web_request(const char* ip, const char* method, const char* url, const char* user_agent) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    strncpy(log_entries[num_log_entries].ip, ip, 16);
    strncpy(log_entries[num_log_entries].method, method, 8);
    strncpy(log_entries[num_log_entries].url, url, 512);
    strncpy(log_entries[num_log_entries].user_agent, user_agent, 512);
    log_entries[num_log_entries].timestamp = time(NULL);

    num_log_entries++;
}

void print_log_entry(int index) {
    if (index < 0 || index >= num_log_entries) {
        printf("Invalid log entry index\n");
        return;
    }

    printf("IP: %s\n", log_entries[index].ip);
    printf("Method: %s\n", log_entries[index].method);
    printf("URL: %s\n", log_entries[index].url);
    printf("User-Agent: %s\n", log_entries[index].user_agent);
    printf("Timestamp: %ld\n\n", log_entries[index].timestamp);
}

void print_log() {
    printf("Log:\n");
    for (int i = 0; i < num_log_entries; i++) {
        print_log_entry(i);
    }
}

int main() {
    log_web_request("192.168.1.1", "GET", "/index.html", "Mozilla/5.0");
    log_web_request("192.168.1.2", "POST", "/login.php", "Chrome/60.0");
    log_web_request("192.168.1.3", "PUT", "/data.json", "Safari/12.0");

    print_log();

    return 0;
}