//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char method[10];
    char url[1024];
    int status_code;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_http_request(const char* ip, const char* method, const char* url, int status_code) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    strcpy(log_entries[num_log_entries].ip, ip);
    strcpy(log_entries[num_log_entries].method, method);
    strcpy(log_entries[num_log_entries].url, url);
    log_entries[num_log_entries].status_code = status_code;

    num_log_entries++;
}

void analyze_logs() {
    int num_suspicious_requests = 0;

    for (int i = 0; i < num_log_entries; i++) {
        if (strstr(log_entries[i].url, "admin")!= NULL) {
            num_suspicious_requests++;
        }
    }

    if (num_suspicious_requests > 0) {
        printf("Possible intrusion detected!\n");
    } else {
        printf("No suspicious requests found.\n");
    }
}

int main() {
    log_http_request("192.168.1.1", "GET", "/admin/login.php", 200);
    log_http_request("192.168.1.2", "POST", "/admin/settings.php", 403);
    log_http_request("192.168.1.3", "GET", "/admin/logout.php", 302);

    analyze_logs();

    return 0;
}