//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 256

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
};

int log_entries = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void add_log_entry(char* message) {
    if (log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    struct log_entry* entry = &log[log_entries];
    entry->timestamp = time(NULL);
    strncpy(entry->message, message, MAX_LOG_ENTRY_LENGTH - 1);
    log_entries++;
}

void print_log() {
    for (int i = 0; i < log_entries; i++) {
        printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    srand(time(NULL));

    add_log_entry("System started");

    while (1) {
        int action = rand() % 6;

        switch (action) {
            case 0:
                add_log_entry("User logged in");
                break;
            case 1:
                add_log_entry("File created");
                break;
            case 2:
                add_log_entry("File deleted");
                break;
            case 3:
                add_log_entry("File modified");
                break;
            case 4:
                add_log_entry("Network connection established");
                break;
            case 5:
                add_log_entry("Network connection closed");
                break;
        }

        if (log_entries >= MAX_LOG_ENTRIES) {
            print_log();
            log_entries = 0;
        }

        sleep(1);
    }

    return 0;
}