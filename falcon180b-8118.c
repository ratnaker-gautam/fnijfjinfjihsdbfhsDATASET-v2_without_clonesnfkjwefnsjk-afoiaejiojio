//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 500

typedef struct {
    char ip[16];
    char date[20];
    char time[10];
    char request[50];
    char status[10];
    char bytes[20];
} log_entry;

int main() {
    FILE *fp;
    char line[MAX_LOG_ENTRY_LENGTH];
    log_entry entries[MAX_LOG_ENTRIES];
    int num_entries = 0;
    int i;

    fp = fopen("access.log", "r");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_ENTRY_LENGTH, fp)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Error: Maximum number of log entries reached.\n");
            break;
        }
        strcpy(entries[num_entries].ip, line);
        entries[num_entries].date[0] = '\0';
        entries[num_entries].time[0] = '\0';
        entries[num_entries].request[0] = '\0';
        entries[num_entries].status[0] = '\0';
        entries[num_entries].bytes[0] = '\0';
        num_entries++;
    }

    fclose(fp);

    printf("Log entries:\n");
    for (i = 0; i < num_entries; i++) {
        printf("IP: %s\n", entries[i].ip);
        printf("Date: %s\n", entries[i].date);
        printf("Time: %s\n", entries[i].time);
        printf("Request: %s\n", entries[i].request);
        printf("Status: %s\n", entries[i].status);
        printf("Bytes: %s\n\n", entries[i].bytes);
    }

    return 0;
}