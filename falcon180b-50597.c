//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

char *log_file = "logfile.txt";
char *ip_address = "192.168.1.1";
char *date_range_start = "2022-01-01";
char *date_range_end = "2022-12-31";

typedef struct {
    char *date;
    char *time;
    char *method;
    char *url;
    char *status_code;
    char *user_agent;
} log_entry;

int log_entry_count = 0;
log_entry *log_entries = NULL;

void parse_log_file() {
    FILE *fp = fopen(log_file, "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    char line[4096];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, ip_address)!= NULL) {
            log_entry *entry = malloc(sizeof(log_entry));
            entry->date = strtok(line, " ");
            entry->time = strtok(NULL, " ");
            entry->method = strtok(NULL, " ");
            entry->url = strtok(NULL, " ");
            entry->status_code = strtok(NULL, " ");
            entry->user_agent = strtok(NULL, "\r\n");

            if (strcmp(entry->date, date_range_start) >= 0 && strcmp(entry->date, date_range_end) <= 0) {
                log_entries = realloc(log_entries, sizeof(log_entry) * ++log_entry_count);
                log_entries[log_entry_count - 1] = *entry;
            }

            free(entry);
        }
    }

    fclose(fp);
}

void print_log_entries() {
    printf("Date\tTime\tMethod\tURL\tStatus Code\tUser Agent\n");
    for (int i = 0; i < log_entry_count; i++) {
        printf("%s\t%s\t%s\t%s\t%s\t%s\n", log_entries[i].date, log_entries[i].time, log_entries[i].method, log_entries[i].url, log_entries[i].status_code, log_entries[i].user_agent);
    }
}

int main() {
    parse_log_file();
    print_log_entries();

    return 0;
}