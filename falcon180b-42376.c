//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 256

struct log_entry {
    char ip_address[16];
    char date_time[32];
    char request_type[16];
    char url[256];
};

void log_request(struct log_entry *log, char *ip_address, char *request_type, char *url) {
    strcpy(log->ip_address, ip_address);
    strcpy(log->request_type, request_type);
    strcpy(log->url, url);
    time_t now = time(NULL);
    strftime(log->date_time, 32, "%Y-%m-%d %H:%M:%S", localtime(&now));
}

void print_log_entry(struct log_entry *log) {
    printf("IP Address: %s\n", log->ip_address);
    printf("Date/Time: %s\n", log->date_time);
    printf("Request Type: %s\n", log->request_type);
    printf("URL: %s\n", log->url);
    printf("\n");
}

int main() {
    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    while (1) {
        // Simulate a new web request
        char ip_address[16] = "192.168.1.100";
        char request_type[16] = "GET";
        char url[256] = "/index.html";

        // Check for intrusion
        if (strcmp(request_type, "POST") == 0 && strstr(url, ".php")!= NULL) {
            printf("Possible intrusion detected!\n");
        }

        // Log the request
        log_request(&log_entries[num_entries], ip_address, request_type, url);
        num_entries++;

        // Check if log is full
        if (num_entries == MAX_LOG_ENTRIES) {
            num_entries = 0;
        }

        // Sleep for a second
        sleep(1);
    }

    return 0;
}