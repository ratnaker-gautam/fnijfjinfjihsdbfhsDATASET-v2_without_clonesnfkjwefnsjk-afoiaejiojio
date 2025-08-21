//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char date[20];
    char request[MAX_LOG_ENTRY_LENGTH];
} LogEntry;

int compare_dates(const void *a, const void *b) {
    struct tm tm1, tm2;
    strptime(*(char **)a, "%d/%b/%Y:%H:%M:%S %z", &tm1);
    strptime(*(char **)b, "%d/%b/%Y:%H:%M:%S %z", &tm2);
    return difftime(mktime(&tm1), mktime(&tm2));
}

int main() {
    FILE *logfile;
    char logbuffer[MAX_LOG_ENTRY_LENGTH];
    char *token;
    LogEntry logentries[MAX_LOG_ENTRIES];
    int num_log_entries = 0;

    logfile = fopen(" surrealist_style_access_log", "r");
    if (logfile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(logbuffer, MAX_LOG_ENTRY_LENGTH, logfile)!= NULL) {
        if (num_log_entries >= MAX_LOG_ENTRIES) {
            printf("Log file too large.\n");
            exit(1);
        }

        token = strtok(logbuffer, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(logentries[num_log_entries].ip, token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(logentries[num_log_entries].date, token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(logentries[num_log_entries].request, token);

        num_log_entries++;
    }

    qsort(logentries, num_log_entries, sizeof(LogEntry), compare_dates);

    for (int i = 0; i < num_log_entries; i++) {
        printf("%s %s %s\n", logentries[i].ip, logentries[i].date, logentries[i].request);
    }

    fclose(logfile);
    return 0;
}