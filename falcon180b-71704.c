//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 10000
#define MAX_LOG_ENTRY_SIZE 1024

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
};

int main() {
    FILE *log_file;
    char log_filename[50] = "log.txt";
    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    log_file = fopen(log_filename, "r");

    if (log_file == NULL) {
        printf("Error: Log file not found.\n");
        exit(1);
    }

    while (fscanf(log_file, "%s\n", log_entries[num_entries].message)!= EOF) {
        strtok(log_entries[num_entries].message, " ");
        char *timestamp_str = strtok(NULL, " ");

        if (timestamp_str == NULL) {
            printf("Error: Invalid log entry format.\n");
            exit(1);
        }

        log_entries[num_entries].timestamp = strtol(timestamp_str, NULL, 10);

        num_entries++;

        if (num_entries == MAX_LOG_ENTRIES) {
            break;
        }
    }

    fclose(log_file);

    printf("Log file analysis:\n");
    printf("-------------------\n");

    int i;
    for (i = 0; i < num_entries; i++) {
        struct tm *timestamp = localtime(&log_entries[i].timestamp);
        char timestamp_str[50];

        strftime(timestamp_str, 50, "%Y-%m-%d %H:%M:%S", timestamp);

        printf("%s - %s\n", timestamp_str, log_entries[i].message);
    }

    return 0;
}