//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100

typedef struct {
    time_t timestamp;
    char ip[16];
    char url[256];
} log_entry_t;

log_entry_t log[MAX_LOG_ENTRIES];
int num_entries = 0;

void log_event(char* ip, char* url) {
    time_t now = time(NULL);
    strftime(log[num_entries].timestamp, 26, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcpy(log[num_entries].ip, ip);
    strcpy(log[num_entries].url, url);
    num_entries++;
}

int compare_log_entries(const void* a, const void* b) {
    const log_entry_t* entry_a = (const log_entry_t*)a;
    const log_entry_t* entry_b = (const log_entry_t*)b;

    return strcmp(entry_a->ip, entry_b->ip);
}

void print_log() {
    if (num_entries == 0) {
        printf("No log entries found.\n");
        return;
    }

    qsort(log, num_entries, sizeof(log_entry_t), compare_log_entries);

    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", log[i].timestamp, log[i].url);
    }
}

int main() {
    log_event("192.168.1.1", "/index.html");
    log_event("192.168.1.2", "/login.php");
    log_event("192.168.1.3", "/admin.php");

    print_log();

    return 0;
}