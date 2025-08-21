//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip[16];
    char method[8];
    char uri[256];
    char version[8];
} log_entry_t;

int num_log_entries = 0;
log_entry_t log_entries[MAX_LOG_ENTRIES];

void add_log_entry(const char* ip, const char* method, const char* uri, const char* version) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    strncpy(log_entries[num_log_entries].ip, ip, 16);
    strncpy(log_entries[num_log_entries].method, method, 8);
    strncpy(log_entries[num_log_entries].uri, uri, 256);
    strncpy(log_entries[num_log_entries].version, version, 8);

    num_log_entries++;
}

int main() {
    // Example log entries
    add_log_entry("192.168.1.1", "GET", "/index.html", "HTTP/1.1");
    add_log_entry("192.168.1.2", "POST", "/login.php", "HTTP/1.1");
    add_log_entry("192.168.1.3", "PUT", "/settings.json", "HTTP/1.1");

    // Intrusion detection logic
    int num_suspicious_entries = 0;
    for (int i = 0; i < num_log_entries; i++) {
        if (strstr(log_entries[i].uri, "admin")!= NULL ||
            strstr(log_entries[i].uri, "config")!= NULL ||
            strstr(log_entries[i].uri, "settings")!= NULL) {
            printf("Suspicious entry detected: %s %s %s %s\n", log_entries[i].ip, log_entries[i].method, log_entries[i].uri, log_entries[i].version);
            num_suspicious_entries++;
        }
    }

    if (num_suspicious_entries > 0) {
        printf("Total suspicious entries: %d\n", num_suspicious_entries);
    } else {
        printf("No suspicious entries found.\n");
    }

    return 0;
}