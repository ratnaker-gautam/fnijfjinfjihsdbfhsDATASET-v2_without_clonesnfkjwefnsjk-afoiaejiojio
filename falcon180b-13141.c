//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip[16];
    char date[32];
    char request[MAX_LOG_ENTRY_SIZE];
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void add_log_entry(char* ip, char* date, char* request) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Log is full. Cannot add more entries.\n");
        exit(1);
    }

    strcpy(log_entries[num_log_entries].ip, ip);
    strcpy(log_entries[num_log_entries].date, date);
    strcpy(log_entries[num_log_entries].request, request);

    num_log_entries++;
}

void print_log_entry(int index) {
    printf("IP: %s\n", log_entries[index].ip);
    printf("Date: %s\n", log_entries[index].date);
    printf("Request: %s\n\n", log_entries[index].request);
}

void print_log() {
    printf("Log:\n");
    for (int i = 0; i < num_log_entries; i++) {
        print_log_entry(i);
    }
}

int main() {
    add_log_entry("127.0.0.1", "2022-01-01", "GET /index.html");
    add_log_entry("127.0.0.1", "2022-01-01", "GET /about.html");
    add_log_entry("127.0.0.1", "2022-01-01", "GET /contact.html");

    print_log();

    return 0;
}