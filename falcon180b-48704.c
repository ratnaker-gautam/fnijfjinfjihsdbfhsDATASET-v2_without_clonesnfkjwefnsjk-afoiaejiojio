//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LOG_ENTRIES 1000

struct log_entry {
    char ip[16];
    char date[20];
    char request[MAX_WORD_LENGTH];
    int response_code;
};

void read_log_file(struct log_entry* log, FILE* file) {
    char line[512];
    int entry_count = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (entry_count >= MAX_LOG_ENTRIES) {
            printf("Reached maximum number of log entries.\n");
            break;
        }

        char* token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        strncpy(log[entry_count].ip, token, sizeof(log[entry_count].ip));
        token = strtok(NULL, " ");
        strncpy(log[entry_count].date, token, sizeof(log[entry_count].date));
        token = strtok(NULL, " ");
        strncpy(log[entry_count].request, token, sizeof(log[entry_count].request));
        log[entry_count].response_code = atoi(strtok(NULL, " "));

        entry_count++;
    }
}

void print_log_entries(struct log_entry* log, int count) {
    for (int i = 0; i < count; i++) {
        printf("%-15s %-20s %-40s %d\n", log[i].ip, log[i].date, log[i].request, log[i].response_code);
    }
}

int main() {
    struct log_entry log[MAX_LOG_ENTRIES];
    FILE* file = fopen("logfile.txt", "r");

    if (file == NULL) {
        printf("Could not open log file.\n");
        return 1;
    }

    read_log_file(log, file);
    fclose(file);

    int count = 0;
    for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
        if (log[i].ip[0]!= '\0') {
            count++;
        }
    }

    printf("Total log entries: %d\n", count);
    print_log_entries(log, count);

    return 0;
}