//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_SIZE 1024
#define ALERT_THRESHOLD 5

struct log_entry {
    char ip[16];
    char method[8];
    char url[256];
    int response_code;
};

int log_entries = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void add_log_entry(char* ip, char* method, char* url, int response_code) {
    strncpy(log[log_entries].ip, ip, 16);
    strncpy(log[log_entries].method, method, 8);
    strncpy(log[log_entries].url, url, 256);
    log[log_entries].response_code = response_code;
    log_entries++;
}

int analyze_log() {
    int alerts = 0;
    for(int i=0; i<log_entries; i++) {
        if(strcmp(log[i].method, "POST") == 0 && log[i].response_code == 404) {
            printf("Possible intrusion attempt from IP %s\n", log[i].ip);
            alerts++;
        }
    }
    return alerts;
}

int main() {
    add_log_entry("192.168.1.1", "POST", "/admin/login.php", 404);
    add_log_entry("192.168.1.1", "POST", "/admin/login.php", 404);
    add_log_entry("192.168.1.1", "POST", "/admin/login.php", 404);
    add_log_entry("192.168.1.1", "POST", "/admin/login.php", 404);
    add_log_entry("192.168.1.1", "POST", "/admin/login.php", 404);

    int alerts = analyze_log();

    if(alerts >= ALERT_THRESHOLD) {
        printf("Alert: Possible intrusion attempt from IP %s\n", log[0].ip);
    }

    return 0;
}