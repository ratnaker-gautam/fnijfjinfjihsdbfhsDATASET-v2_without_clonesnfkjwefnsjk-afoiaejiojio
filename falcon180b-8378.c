//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LEN 1024

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LEN];
};

int num_log_entries = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void log_message(const char* message) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        return;
    }
    time_t now = time(NULL);
    strncpy(log[num_log_entries].message, message, MAX_LOG_ENTRY_LEN - 1);
    log[num_log_entries].timestamp = now;
    num_log_entries++;
}

void print_log() {
    for (int i = 0; i < num_log_entries; i++) {
        printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);
    setbuf(stdin, NULL);

    if (geteuid()!= 0) {
        fprintf(stderr, "This program must be run as root.\n");
        exit(1);
    }

    printf("Intrusion detection system started.\n");

    while (true) {
        char input[1024];
        fgets(input, sizeof(input), stdin);

        if (strstr(input, "ALERT")) {
            log_message(input);
            print_log();
        }
    }

    return 0;
}