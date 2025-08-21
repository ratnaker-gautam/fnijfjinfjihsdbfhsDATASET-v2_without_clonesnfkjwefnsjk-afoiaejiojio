//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
};

int log_entries = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void log_message(char *message) {
    if (log_entries >= MAX_LOG_ENTRIES) {
        log_entries = 0;
    }

    strncpy(log[log_entries].message, message, MAX_LOG_ENTRY_SIZE);
    log[log_entries].timestamp = time(NULL);
    log_entries++;
}

void print_log() {
    if (log_entries == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < log_entries; i++) {
        printf("%s %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    srand(time(NULL));

    char *messages[] = {
        "Login attempt from 192.168.1.1",
        "File deleted: /home/user/documents/file.txt",
        "New user created: john",
        "Failed login attempt from 192.168.1.2",
        "File modified: /etc/passwd",
        "System rebooted"
    };

    for (int i = 0; i < 6; i++) {
        log_message(messages[i]);
    }

    print_log();

    return 0;
}