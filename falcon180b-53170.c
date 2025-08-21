//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1000

typedef struct {
    char *ip_address;
    char *request_type;
    char *url;
    char *timestamp;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(char *ip_address, char *request_type, char *url, char *timestamp) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full!\n");
        return;
    }

    log_entry_t *new_entry = &log_entries[num_entries];
    new_entry->ip_address = strdup(ip_address);
    new_entry->request_type = strdup(request_type);
    new_entry->url = strdup(url);
    new_entry->timestamp = strdup(timestamp);

    num_entries++;
}

void print_log_entries() {
    if (num_entries == 0) {
        printf("Log is empty!\n");
        return;
    }

    printf("Log Entries:\n");
    printf("--------------------\n");
    for (int i = 0; i < num_entries; i++) {
        log_entry_t *entry = &log_entries[i];
        printf("IP Address: %s\n", entry->ip_address);
        printf("Request Type: %s\n", entry->request_type);
        printf("URL: %s\n", entry->url);
        printf("Timestamp: %s\n\n", entry->timestamp);
    }
}

void clear_log() {
    for (int i = 0; i < num_entries; i++) {
        log_entry_t *entry = &log_entries[i];
        free(entry->ip_address);
        free(entry->request_type);
        free(entry->url);
        free(entry->timestamp);
    }

    num_entries = 0;
}

int main() {
    add_log_entry("192.168.0.1", "GET", "/index.html", "2022-03-01 12:34:56");
    add_log_entry("192.168.0.2", "POST", "/login.php", "2022-03-01 12:35:56");
    add_log_entry("192.168.0.3", "PUT", "/user.php", "2022-03-01 12:36:56");

    print_log_entries();

    clear_log();

    return 0;
}