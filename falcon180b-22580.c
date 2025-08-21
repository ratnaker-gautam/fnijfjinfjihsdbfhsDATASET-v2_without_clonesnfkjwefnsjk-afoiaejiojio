//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_LINES 1000

typedef struct {
    char *ip;
    char *date;
    char *url;
} log_entry;

log_entry log[MAX_LOG_LINES];
int num_logs = 0;

void add_log(char *line) {
    if (num_logs >= MAX_LOG_LINES) {
        return;
    }

    log_entry entry;
    strcpy(entry.ip, "");
    strcpy(entry.date, "");
    strcpy(entry.url, "");

    char *token = strtok(line, " ");
    while (token!= NULL) {
        if (strncmp(token, "IP=", 3) == 0) {
            strcpy(entry.ip, token + 3);
        } else if (strncmp(token, "DATE=", 5) == 0) {
            strcpy(entry.date, token + 5);
        } else if (strncmp(token, "URL=", 4) == 0) {
            strcpy(entry.url, token + 4);
        }

        token = strtok(NULL, " ");
    }

    log[num_logs++] = entry;
}

void print_log() {
    for (int i = 0; i < num_logs; i++) {
        printf("%-15s %-20s %-30s\n", log[i].ip, log[i].date, log[i].url);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];

    file = fopen("log.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open log file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        add_log(line);
    }

    fclose(file);

    print_log();

    return 0;
}