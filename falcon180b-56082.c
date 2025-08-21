//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 512

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
};

int log_count = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void add_log_entry(const char* message) {
    if (log_count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Error: Log is full.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm_now);

    strncpy(log[log_count].message, message, MAX_LOG_ENTRY_LENGTH - 1);
    log[log_count].message[MAX_LOG_ENTRY_LENGTH - 1] = '\0';

    log[log_count].timestamp = now;
    log_count++;
}

int main() {
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    char input_buffer[MAX_LOG_ENTRY_LENGTH];
    while (fgets(input_buffer, sizeof(input_buffer), stdin)!= NULL) {
        char* message_start = strchr(input_buffer, ':');
        if (message_start == NULL) {
            fprintf(stderr, "Error: Invalid log format.\n");
            continue;
        }

        *message_start = '\0';
        message_start++;
        while (isspace(*message_start)) {
            message_start++;
        }

        add_log_entry(message_start);
    }

    printf("Log entries:\n");
    for (int i = 0; i < log_count; i++) {
        printf("%s: %s\n", ctime(&log[i].timestamp), log[i].message);
    }

    return 0;
}