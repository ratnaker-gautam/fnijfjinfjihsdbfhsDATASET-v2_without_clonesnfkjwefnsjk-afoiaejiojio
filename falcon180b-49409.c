//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1000

typedef struct {
    char log_entry[MAX_LOG_ENTRY_LENGTH];
    time_t log_time;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void add_log_entry(char* log_entry)
{
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full\n");
        return;
    }
    strcpy(log_entries[num_log_entries].log_entry, log_entry);
    time(&log_entries[num_log_entries].log_time);
    num_log_entries++;
}

void print_log_entries()
{
    printf("Log Entries:\n");
    for (int i = 0; i < num_log_entries; i++) {
        printf("%s - %s\n", log_entries[i].log_entry, ctime(&log_entries[i].log_time));
    }
}

void clear_log()
{
    num_log_entries = 0;
}

int main()
{
    char log_file_name[MAX_LOG_ENTRY_LENGTH];
    printf("Enter log file name: ");
    scanf("%s", log_file_name);

    FILE* log_file = fopen(log_file_name, "r");
    if (log_file == NULL) {
        printf("Error: Log file not found\n");
        return 1;
    }

    char log_entry[MAX_LOG_ENTRY_LENGTH];
    while (fgets(log_entry, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        add_log_entry(log_entry);
    }

    fclose(log_file);

    print_log_entries();

    return 0;
}