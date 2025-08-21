//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINES 1000
#define MAX_LOG_LINE_LEN 1024

struct log_entry {
    char ip[16];
    char date[32];
    char time[32];
    char method[8];
    char url[256];
    char status[32];
};

int main() {
    FILE *log_file;
    char log_line[MAX_LOG_LINE_LEN];
    struct log_entry entry;
    int entry_count = 0;

    log_file = fopen("access.log", "r");

    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    while (fgets(log_line, MAX_LOG_LINE_LEN, log_file)!= NULL) {
        if (entry_count >= MAX_LOG_LINES) {
            printf("Error: Reached maximum number of log entries.\n");
            break;
        }

        int len = strlen(log_line);
        if (len < 10) {
            continue;
        }

        if (sscanf(log_line, "%15s %31s %31s \"%7s %s %s\" %2d", entry.ip, entry.date, entry.time, entry.method, entry.url, entry.status)!= 6) {
            continue;
        }

        printf("%-15s %-30s %-30s %-10s %-100s %d\n", entry.ip, entry.date, entry.time, entry.method, entry.url, atoi(entry.status));
        entry_count++;
    }

    fclose(log_file);

    return 0;
}