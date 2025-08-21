//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip[16];
    char method[8];
    char url[256];
    char user_agent[512];
    time_t timestamp;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_web_request(const char* ip, const char* method, const char* url, const char* user_agent) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    log_entry_t* entry = &log_entries[num_log_entries];
    strcpy(entry->ip, ip);
    strcpy(entry->method, method);
    strcpy(entry->url, url);
    strcpy(entry->user_agent, user_agent);
    entry->timestamp = time(NULL);

    num_log_entries++;
}

void analyze_log_entries() {
    int num_suspicious_entries = 0;

    for (int i = 0; i < num_log_entries; i++) {
        log_entry_t* entry = &log_entries[i];

        if (strstr(entry->user_agent, "python") || strstr(entry->user_agent, "perl")) {
            printf("Suspicious entry at %s: %s %s %s\n", ctime(&entry->timestamp), entry->ip, entry->method, entry->url);
            num_suspicious_entries++;
        }
    }

    if (num_suspicious_entries > 0) {
        printf("Found %d suspicious entries.\n", num_suspicious_entries);
    } else {
        printf("No suspicious entries found.\n");
    }
}

int main() {
    log_web_request("192.168.1.1", "GET", "/index.html", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");
    log_web_request("192.168.1.2", "POST", "/login.php", "Python/3.6.0");
    log_web_request("192.168.1.3", "GET", "/admin.php", "Perl/5.20.2");

    analyze_log_entries();

    return 0;
}