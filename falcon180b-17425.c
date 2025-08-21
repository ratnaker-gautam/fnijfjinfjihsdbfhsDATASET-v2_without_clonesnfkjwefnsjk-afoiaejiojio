//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char method[8];
    char uri[64];
    int status_code;
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_http_request(const char* ip, const char* method, const char* uri, int status_code) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    strncpy(log[num_log_entries].ip, ip, 16);
    strncpy(log[num_log_entries].method, method, 8);
    strncpy(log[num_log_entries].uri, uri, 64);
    log[num_log_entries].status_code = status_code;

    num_log_entries++;
}

void analyze_logs() {
    int num_suspicious_entries = 0;

    for (int i = 0; i < num_log_entries; i++) {
        if (log[i].status_code == 404) {
            printf("Suspicious activity detected: 404 error for %s\n", log[i].uri);
            num_suspicious_entries++;
        }
    }

    if (num_suspicious_entries > 0) {
        printf("Total suspicious entries: %d\n", num_suspicious_entries);
    } else {
        printf("No suspicious activity detected.\n");
    }
}

int main() {
    log_http_request("192.168.1.1", "GET", "/", 200);
    log_http_request("192.168.1.2", "POST", "/login", 200);
    log_http_request("192.168.1.3", "GET", "/admin", 404);
    log_http_request("192.168.1.4", "GET", "/index.html", 200);
    log_http_request("192.168.1.5", "POST", "/register", 404);

    analyze_logs();

    return 0;
}