//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char method[8];
    char url[256];
    char user_agent[512];
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_http_request(char* ip, char* method, char* url, char* user_agent) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    LogEntry entry;
    strcpy(entry.ip, ip);
    strcpy(entry.method, method);
    strcpy(entry.url, url);
    strcpy(entry.user_agent, user_agent);

    log_entries[num_log_entries++] = entry;
}

void analyze_logs() {
    int num_suspicious_entries = 0;

    for (int i = 0; i < num_log_entries; i++) {
        LogEntry entry = log_entries[i];

        if (strstr(entry.url, "admin")!= NULL && strstr(entry.url, ".php")!= NULL) {
            printf("Suspicious activity detected: %s\n", entry.url);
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
    log_http_request("192.168.1.1", "GET", "/admin/settings.php", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");
    log_http_request("192.168.1.2", "POST", "/admin/login.php", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");
    log_http_request("192.168.1.3", "GET", "/admin/users.php", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");

    analyze_logs();

    return 0;
}