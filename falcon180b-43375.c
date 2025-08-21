//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

struct log_entry {
    time_t timestamp;
    char ip_address[16];
    char request_method[8];
    char request_uri[256];
    int response_code;
};

void log_request(struct log_entry *log_entry) {
    time(&log_entry->timestamp);
    strcpy(log_entry->ip_address, "192.168.1.1");
    strcpy(log_entry->request_method, "GET");
    strcpy(log_entry->request_uri, "/index.html");
    log_entry->response_code = 200;
}

void analyze_log(struct log_entry *log_entries, int num_log_entries) {
    int num_successful_requests = 0;
    int num_failed_requests = 0;
    int num_suspicious_requests = 0;

    for (int i = 0; i < num_log_entries; i++) {
        if (log_entries[i].response_code >= 200 && log_entries[i].response_code < 400) {
            num_successful_requests++;
        } else if (log_entries[i].response_code >= 400 && log_entries[i].response_code < 500) {
            num_failed_requests++;
        } else if (log_entries[i].response_code >= 500 && log_entries[i].response_code < 600) {
            num_suspicious_requests++;
        }
    }

    printf("Total successful requests: %d\n", num_successful_requests);
    printf("Total failed requests: %d\n", num_failed_requests);
    printf("Total suspicious requests: %d\n", num_suspicious_requests);
}

int main() {
    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_log_entries = 0;

    log_request(log_entries + num_log_entries);
    num_log_entries++;

    for (int i = 0; i < 100; i++) {
        log_request(log_entries + num_log_entries);
        num_log_entries++;
    }

    analyze_log(log_entries, num_log_entries);

    return 0;
}