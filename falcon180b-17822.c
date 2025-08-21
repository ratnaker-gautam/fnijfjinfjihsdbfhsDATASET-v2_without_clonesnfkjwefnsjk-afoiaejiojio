//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char* ip_address;
    int status_code;
    char* request_method;
    char* request_url;
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(char* ip_address, int status_code, char* request_method, char* request_url) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full.\n");
        return;
    }

    LogEntry entry = {
       .ip_address = strdup(ip_address),
       .status_code = status_code,
       .request_method = strdup(request_method),
       .request_url = strdup(request_url)
    };

    log_entries[num_entries++] = entry;
}

void print_log_entries() {
    printf("IP Address\tStatus Code\tRequest Method\tRequest URL\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\t%s\t%s\n", log_entries[i].ip_address, log_entries[i].status_code, log_entries[i].request_method, log_entries[i].request_url);
    }
}

void clear_log() {
    for (int i = 0; i < num_entries; i++) {
        free(log_entries[i].ip_address);
        free(log_entries[i].request_method);
        free(log_entries[i].request_url);
    }
    num_entries = 0;
}

int main() {
    add_log_entry("192.168.0.1", 200, "GET", "/index.html");
    add_log_entry("192.168.0.2", 404, "POST", "/login.html");
    add_log_entry("192.168.0.3", 500, "PUT", "/settings.html");

    print_log_entries();

    clear_log();

    return 0;
}