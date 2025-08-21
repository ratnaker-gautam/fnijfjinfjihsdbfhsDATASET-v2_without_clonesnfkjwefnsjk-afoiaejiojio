//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 2048

struct log_entry {
    char ip[16];
    char date[20];
    char time[10];
    char method[10];
    char url[2048];
    int status_code;
};

void parse_log_entry(char *line, struct log_entry *entry) {
    char *ptr = strtok(line, " ");
    strcpy(entry->ip, ptr);

    ptr = strtok(NULL, " ");
    strcpy(entry->date, ptr);

    ptr = strtok(NULL, " ");
    strcpy(entry->time, ptr);

    ptr = strtok(NULL, " ");
    strcpy(entry->method, ptr);

    ptr = strtok(NULL, " ");
    strcpy(entry->url, ptr);

    entry->status_code = atoi(strtok(NULL, " "));
}

int compare_log_entries(const void *a, const void *b) {
    const struct log_entry *entry1 = (const struct log_entry *)a;
    const struct log_entry *entry2 = (const struct log_entry *)b;

    if (entry1->status_code > entry2->status_code) {
        return -1;
    } else if (entry1->status_code < entry2->status_code) {
        return 1;
    } else {
        return 0;
    }
}

void print_log_entry(struct log_entry *entry) {
    printf("IP: %s\n", entry->ip);
    printf("Date: %s\n", entry->date);
    printf("Time: %s\n", entry->time);
    printf("Method: %s\n", entry->method);
    printf("URL: %s\n", entry->url);
    printf("Status Code: %d\n\n", entry->status_code);
}

int main() {
    char log_file[256] = "log.txt";
    FILE *fp = fopen(log_file, "r");

    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_log_entries = 0;

    while (fgets(log_entries[num_log_entries].ip, sizeof(log_entries[num_log_entries].ip), fp)!= NULL) {
        parse_log_entry(log_entries[num_log_entries].ip, &log_entries[num_log_entries]);
        num_log_entries++;

        if (num_log_entries == MAX_LOG_ENTRIES) {
            break;
        }
    }

    fclose(fp);

    qsort(log_entries, num_log_entries, sizeof(struct log_entry), compare_log_entries);

    for (int i = 0; i < num_log_entries; i++) {
        print_log_entry(&log_entries[i]);
    }

    return 0;
}