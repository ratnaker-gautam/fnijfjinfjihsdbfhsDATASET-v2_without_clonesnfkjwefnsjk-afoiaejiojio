//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_ENTRIES 10000

struct log_entry {
    char ip[16];
    char date[32];
    char request[MAX_LINE_LENGTH];
};

int log_entries = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void parse_log_line(char *line) {
    char *ip, *date, *request;
    int len;

    // Extract IP address
    ip = strtok(line, " ");
    len = strlen(ip);
    if (len > 15) {
        len = 15;
    }
    strncpy(log[log_entries].ip, ip, len);
    log[log_entries].ip[len] = '\0';

    // Extract date and time
    date = strtok(NULL, " ");
    strncpy(log[log_entries].date, date, 31);
    log[log_entries].date[31] = '\0';

    // Extract request
    request = strtok(NULL, " ");
    len = strlen(request);
    if (len > MAX_LINE_LENGTH - 1) {
        len = MAX_LINE_LENGTH - 1;
    }
    strncpy(log[log_entries].request, request, len);
    log[log_entries].request[len] = '\0';

    log_entries++;
}

void print_log_entries() {
    int i;

    for (i = 0; i < log_entries; i++) {
        printf("%s - %s - %s\n", log[i].ip, log[i].date, log[i].request);
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int len;

    fp = fopen("access.log", "r");
    if (fp == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    log_entries = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        len = strlen(line);
        if (line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        parse_log_line(line);
    }

    fclose(fp);

    print_log_entries();

    return 0;
}