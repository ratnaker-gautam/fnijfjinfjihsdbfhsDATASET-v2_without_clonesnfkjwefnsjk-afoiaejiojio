//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Dennis Ritchie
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

int main() {
    FILE *log_file;
    char line[MAX_LOG_ENTRY_LENGTH];
    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Log file is full. Discarding new entries.\n");
            break;
        }

        struct log_entry entry;
        strptime(line, "%Y-%m-%d %H:%M:%S", &entry.timestamp);
        strcpy(entry.message, line);

        log_entries[num_entries] = entry;
        num_entries++;
    }

    fclose(log_file);

    if (num_entries == 0) {
        printf("Log file is empty.\n");
        exit(0);
    }

    printf("Log file:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s", ctime(&log_entries[i].timestamp));
        printf(" %s\n", log_entries[i].message);
    }

    return 0;
}