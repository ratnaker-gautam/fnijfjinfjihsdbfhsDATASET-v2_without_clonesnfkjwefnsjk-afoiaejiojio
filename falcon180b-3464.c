//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 200

// Struct for log entries
typedef struct {
    char ip[16];
    char date[20];
    char url[200];
} log_entry;

// Function prototypes
void log_web_request(log_entry* entry, char* ip, char* url);
void print_log_entries(log_entry* log, int num_entries);

// Global variables
log_entry log[MAX_LOG_ENTRIES];
int num_entries = 0;

int main() {
    log_entry entry;
    char ip[16];
    char url[200];
    int i;

    // Initialize log
    for (i = 0; i < MAX_LOG_ENTRIES; i++) {
        strcpy(log[i].ip, "");
        strcpy(log[i].date, "");
        strcpy(log[i].url, "");
    }

    while (1) {
        printf("Enter IP address: ");
        scanf("%s", ip);

        printf("Enter requested URL: ");
        scanf("%s", url);

        log_web_request(&entry, ip, url);
        num_entries++;

        if (num_entries >= MAX_LOG_ENTRIES) {
            num_entries = 0;
        }
    }

    return 0;
}

// Function to log web requests
void log_web_request(log_entry* entry, char* ip, char* url) {
    time_t now = time(0);
    struct tm* tm = localtime(&now);
    strftime(entry->date, 20, "%Y-%m-%d %H:%M:%S", tm);
    strcpy(entry->ip, ip);
    strcpy(entry->url, url);
}

// Function to print log entries
void print_log_entries(log_entry* log, int num_entries) {
    int i;

    for (i = 0; i < num_entries; i++) {
        printf("IP: %s\nDate: %s\nURL: %s\n", log[i].ip, log[i].date, log[i].url);
    }
}