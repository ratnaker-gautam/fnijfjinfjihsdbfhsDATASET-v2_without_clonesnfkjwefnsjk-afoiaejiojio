//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 100

typedef struct {
    char date[20];
    char time[20];
    char ip[20];
    char request[100];
    char response_code[20];
} log_entry;

int main(int argc, char *argv[]) {
    if(argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    FILE *log_file = fopen(argv[1], "r");
    if(log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    log_entry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    char line[MAX_LOG_SIZE];
    while(fgets(line, MAX_LOG_SIZE, log_file)!= NULL) {
        if(num_entries >= MAX_LOG_ENTRIES) {
            printf("Error: Log file is too large.\n");
            exit(1);
        }

        log_entry *entry = &log_entries[num_entries];
        strncpy(entry->date, line, 19);
        entry->date[19] = '\0';
        strncpy(entry->time, line + 20, 19);
        entry->time[19] = '\0';
        strncpy(entry->ip, line + 40, 19);
        entry->ip[19] = '\0';
        strncpy(entry->request, line + 60, 99);
        entry->request[99] = '\0';
        strncpy(entry->response_code, line + 160, 19);
        entry->response_code[19] = '\0';

        num_entries++;
    }

    fclose(log_file);

    printf("Log file analysis:\n");
    printf("===================\n");

    int total_entries = 0;
    int total_200s = 0;
    int total_404s = 0;

    for(int i = 0; i < num_entries; i++) {
        if(strcmp(log_entries[i].response_code, "200") == 0) {
            total_entries++;
            total_200s++;
        } else if(strcmp(log_entries[i].response_code, "404") == 0) {
            total_entries++;
            total_404s++;
        }
    }

    printf("Total entries: %d\n", total_entries);
    printf("Successful requests (200): %d\n", total_200s);
    printf("Failed requests (404): %d\n", total_404s);

    return 0;
}