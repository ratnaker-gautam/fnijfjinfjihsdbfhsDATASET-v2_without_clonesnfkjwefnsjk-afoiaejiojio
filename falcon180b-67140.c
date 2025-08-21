//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip[16];
    char method[8];
    char url[256];
    char user_agent[512];
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_http_request(const char* ip, const char* method, const char* url, const char* user_agent) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    log_entry_t entry;
    strncpy(entry.ip, ip, sizeof(entry.ip));
    strncpy(entry.method, method, sizeof(entry.method));
    strncpy(entry.url, url, sizeof(entry.url));
    strncpy(entry.user_agent, user_agent, sizeof(entry.user_agent));

    log_entries[num_log_entries++] = entry;
}

void analyze_logs() {
    for (int i = 0; i < num_log_entries; i++) {
        log_entry_t entry = log_entries[i];

        if (strstr(entry.url, "admin")!= NULL && strstr(entry.user_agent, "curl")!= NULL) {
            printf("Possible intrusion attempt from %s\n", entry.ip);
        }
    }
}

int main() {
    log_http_request("192.168.1.1", "GET", "/admin/login.php", "curl/7.68.0");
    log_http_request("192.168.1.2", "POST", "/admin/settings.php", "curl/7.68.0");
    log_http_request("192.168.1.3", "GET", "/admin/users.php", "curl/7.68.0");

    analyze_logs();

    return 0;
}