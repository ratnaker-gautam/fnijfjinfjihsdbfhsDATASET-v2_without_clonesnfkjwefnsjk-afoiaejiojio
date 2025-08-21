//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char method[10];
    char url[1024];
    char user_agent[1024];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_entry(char* ip, char* method, char* url, char* user_agent) {
    strcpy(log[num_log_entries].ip, ip);
    strcpy(log[num_log_entries].method, method);
    strcpy(log[num_log_entries].url, url);
    strcpy(log[num_log_entries].user_agent, user_agent);
    log[num_log_entries].timestamp = time(NULL);
    num_log_entries++;
}

void analyze_log() {
    int i;
    char* suspicious_ips[] = {"192.168.1.1", "10.0.0.1", "172.16.0.1"};
    for (i = 0; i < num_log_entries; i++) {
        if (strstr(log[i].url, "admin")!= NULL || strstr(log[i].url, "login")!= NULL) {
            printf("Potential intrusion attempt from %s at %s\n", log[i].ip, ctime(&log[i].timestamp));
        }
        int j;
        for (j = 0; j < sizeof(suspicious_ips)/sizeof(suspicious_ips[0]); j++) {
            if (strcmp(log[i].ip, suspicious_ips[j]) == 0) {
                printf("Suspicious activity detected from IP %s\n", log[i].ip);
            }
        }
    }
}

int main() {
    log_entry("192.168.1.100", "GET", "/admin/login.php", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");
    log_entry("10.0.0.100", "POST", "/admin/settings.php", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");
    log_entry("172.16.0.100", "GET", "/login.php", "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");
    analyze_log();
    return 0;
}