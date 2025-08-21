//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 256

typedef struct {
    char ip[16];
    char date_time[32];
    char request[MAX_LOG_ENTRY_LENGTH];
} log_entry;

int main() {
    FILE *log_file;
    char log_buffer[MAX_LOG_ENTRY_LENGTH];
    char *token;
    log_entry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error opening log file\n");
        return 1;
    }

    while (fgets(log_buffer, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Log file too large\n");
            return 1;
        }
        token = strtok(log_buffer, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(log_entries[num_entries].ip, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(log_entries[num_entries].date_time, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(log_entries[num_entries].request, token);
        num_entries++;
    }

    fclose(log_file);

    printf("Number of entries: %d\n", num_entries);

    for (int i = 0; i < num_entries; i++) {
        printf("IP: %s\n", log_entries[i].ip);
        printf("Date/Time: %s\n", log_entries[i].date_time);
        printf("Request: %s\n\n", log_entries[i].request);
    }

    return 0;
}