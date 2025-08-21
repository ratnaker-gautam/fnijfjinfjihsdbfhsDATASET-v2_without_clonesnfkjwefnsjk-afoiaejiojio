//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 10000
#define MAX_LOG_ENTRY_SIZE 512

struct log_entry {
    char message[MAX_LOG_ENTRY_SIZE];
    time_t timestamp;
};

int log_index = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void log_message(const char* message) {
    if (log_index >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Error: log is full!\n");
        return;
    }

    strncpy(log[log_index].message, message, MAX_LOG_ENTRY_SIZE - 1);
    log[log_index].message[MAX_LOG_ENTRY_SIZE - 1] = '\0';

    time_t now = time(NULL);
    log[log_index].timestamp = now;

    ++log_index;
}

void print_log() {
    if (log_index == 0) {
        fprintf(stdout, "Log is empty.\n");
        return;
    }

    fprintf(stdout, "Log:\n");
    for (int i = 0; i < log_index; ++i) {
        fprintf(stdout, "[%ld] %s\n", log[i].timestamp, log[i].message);
    }
}

int main() {
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    char input[MAX_LOG_ENTRY_SIZE];
    while (fgets(input, MAX_LOG_ENTRY_SIZE, stdin)) {
        int input_len = strlen(input);
        if (input_len > 0 && input[input_len - 1] == '\n') {
            input[--input_len] = '\0';
        }

        if (input_len == 0) {
            continue;
        }

        log_message(input);
    }

    print_log();

    return 0;
}