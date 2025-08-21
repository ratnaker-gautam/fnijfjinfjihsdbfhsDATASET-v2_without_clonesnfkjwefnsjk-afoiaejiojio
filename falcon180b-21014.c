//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRY_SIZE 100

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
} log_entry_t;

int log_size = 0;
log_entry_t log[MAX_LOG_SIZE];

void add_log_entry(const char* message) {
    if (log_size >= MAX_LOG_SIZE) {
        return;
    }

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[20];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    log_size++;
    log[log_size - 1].timestamp = now;
    strncpy(log[log_size - 1].message, message, MAX_LOG_ENTRY_SIZE - 1);
    log[log_size - 1].message[MAX_LOG_ENTRY_SIZE - 1] = '\0';
}

void print_log() {
    printf("Log:\n");
    for (int i = 0; i < log_size; i++) {
        printf("%s: %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    add_log_entry("Program started");

    printf("Enter some text:\n");
    char input[MAX_LOG_ENTRY_SIZE];
    fgets(input, MAX_LOG_ENTRY_SIZE, stdin);

    add_log_entry(input);

    printf("Log:\n");
    print_log();

    return 0;
}