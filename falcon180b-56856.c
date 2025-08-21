//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 10000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char date[32];
    char time[8];
    char request[1024];
    int status_code;
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void parse_log_entry(char* line) {
    char* token;
    log_entry* entry = &log[num_entries];

    token = strtok(line, " ");
    strcpy(entry->ip, token);

    token = strtok(NULL, " ");
    strcpy(entry->date, token);

    token = strtok(NULL, " ");
    strcpy(entry->time, token);

    token = strtok(NULL, " ");
    strcpy(entry->request, token);

    entry->status_code = atoi(strtok(NULL, " "));

    num_entries++;
}

void print_summary() {
    int i;
    int total_requests = 0;
    int total_200_responses = 0;
    int total_404_responses = 0;

    printf("=== Summary ===\n");
    printf("Total requests: %d\n", num_entries);

    for(i = 0; i < num_entries; i++) {
        if(log[i].status_code == 200) {
            total_200_responses++;
        } else if(log[i].status_code == 404) {
            total_404_responses++;
        }
        total_requests++;
    }

    printf("200 responses: %d (%d%%)\n", total_200_responses, (int)((float)total_200_responses / total_requests * 100));
    printf("404 responses: %d (%d%%)\n", total_404_responses, (int)((float)total_404_responses / total_requests * 100));
}

int main() {
    FILE* fp;
    char line[MAX_LOG_ENTRY_LENGTH];
    int i;

    fp = fopen("access.log", "r");

    if(fp == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    num_entries = 0;

    while(fgets(line, MAX_LOG_ENTRY_LENGTH, fp)!= NULL) {
        parse_log_entry(line);

        if(num_entries == MAX_LOG_ENTRIES) {
            break;
        }
    }

    fclose(fp);

    print_summary();

    return 0;
}