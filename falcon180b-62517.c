//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip[16];
    char method[10];
    char url[1024];
    int response_code;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_http_request(const char* ip, const char* method, const char* url, int response_code) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    strncpy(log_entries[num_log_entries].ip, ip, sizeof(log_entries[num_log_entries].ip));
    strncpy(log_entries[num_log_entries].method, method, sizeof(log_entries[num_log_entries].method));
    strncpy(log_entries[num_log_entries].url, url, sizeof(log_entries[num_log_entries].url));
    log_entries[num_log_entries].response_code = response_code;

    num_log_entries++;
}

void analyze_log() {
    int num_attacks = 0;

    for (int i = 0; i < num_log_entries; i++) {
        if (log_entries[i].response_code == 401) {
            printf("Possible authentication failure from IP %s at %s\n", log_entries[i].ip, log_entries[i].url);
            num_attacks++;
        } else if (log_entries[i].response_code == 403) {
            printf("Possible access denied from IP %s at %s\n", log_entries[i].ip, log_entries[i].url);
            num_attacks++;
        } else if (log_entries[i].response_code == 404) {
            printf("Possible page not found from IP %s at %s\n", log_entries[i].ip, log_entries[i].url);
            num_attacks++;
        }
    }

    if (num_attacks > 0) {
        printf("A total of %d possible attacks detected.\n", num_attacks);
    } else {
        printf("No attacks detected.\n");
    }
}

int main() {
    log_http_request("192.168.1.1", "GET", "/admin.php", 200);
    log_http_request("192.168.1.2", "POST", "/login.php", 401);
    log_http_request("192.168.1.3", "GET", "/secret.php", 403);
    log_http_request("192.168.1.4", "GET", "/404.php", 404);

    analyze_log();

    return 0;
}