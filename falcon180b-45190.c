//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip[16];
    char date[32];
    char request[1024];
    int response_code;
} log_entry;

void read_log_file(char *filename, log_entry *entries, int *num_entries) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("error: could not open log file '%s'\n", filename);
        exit(1);
    }

    char line[1024];
    int line_num = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (line_num >= MAX_LOG_ENTRIES) {
            printf("warning: reached maximum number of log entries\n");
            break;
        }

        log_entry entry;
        memset(&entry, 0, sizeof(entry));

        char *ptr = strtok(line, " ");
        if (ptr == NULL) {
            continue;
        }
        strncpy(entry.ip, ptr, sizeof(entry.ip));

        ptr = strtok(NULL, " ");
        if (ptr == NULL) {
            continue;
        }
        strncpy(entry.date, ptr, sizeof(entry.date));

        ptr = strtok(NULL, " ");
        if (ptr == NULL) {
            continue;
        }
        strncpy(entry.request, ptr, sizeof(entry.request));

        entry.response_code = atoi(strtok(NULL, " "));

        entries[line_num] = entry;
        line_num++;
    }

    fclose(file);

    *num_entries = line_num;
}

void print_log_entries(log_entry *entries, int num_entries) {
    printf("ip\tdate\trequest\tresponse code\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%s\t%d\n", entries[i].ip, entries[i].date, entries[i].request, entries[i].response_code);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    log_entry entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    read_log_file(argv[1], entries, &num_entries);
    print_log_entries(entries, num_entries);

    return 0;
}