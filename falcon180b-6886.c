//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
};

void add_log_entry(struct log_entry* log, int index, const char* message) {
    strncpy(log[index].message, message, MAX_LOG_ENTRY_LENGTH);
    log[index].timestamp = time(NULL);
}

void print_log_entry(const struct log_entry* log_entry) {
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", localtime(&log_entry->timestamp));
    printf("%s: %s\n", timestamp_str, log_entry->message);
}

void print_log(const struct log_entry* log, int count) {
    for (int i = 0; i < count; i++) {
        print_log_entry(&log[i]);
    }
}

int main() {
    struct log_entry log[MAX_LOG_ENTRIES];
    int log_count = 0;

    while (log_count < MAX_LOG_ENTRIES) {
        char input[MAX_LOG_ENTRY_LENGTH];
        printf("Enter log message: ");
        fgets(input, sizeof(input), stdin);

        if (strlen(input) == 0 || input[0] == '\n') {
            continue;
        }

        add_log_entry(log, log_count++, input);
    }

    print_log(log, log_count);

    return 0;
}