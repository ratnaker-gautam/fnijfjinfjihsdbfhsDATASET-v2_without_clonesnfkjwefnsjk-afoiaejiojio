//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1000

struct log_entry {
    char ip[16];
    char date[20];
    char time[10];
    char method[10];
    char url[256];
    char user_agent[256];
};

int log_entries = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void add_log_entry(char* ip, char* date, char* time, char* method, char* url, char* user_agent) {
    strcpy(log[log_entries].ip, ip);
    strcpy(log[log_entries].date, date);
    strcpy(log[log_entries].time, time);
    strcpy(log[log_entries].method, method);
    strcpy(log[log_entries].url, url);
    strcpy(log[log_entries].user_agent, user_agent);
    log_entries++;
}

void analyze_log() {
    FILE* log_file = fopen("access.log", "r");
    char line[MAX_LOG_ENTRY_LENGTH];
    while (fgets(line, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        char* ip = strtok(line, " ");
        char* date = strtok(NULL, " ");
        char* time = strtok(NULL, " ");
        char* method = strtok(NULL, " ");
        char* url = strtok(NULL, " ");
        char* user_agent = strtok(NULL, " ");
        add_log_entry(ip, date, time, method, url, user_agent);
    }
    fclose(log_file);
}

void detect_intrusions() {
    int i;
    for (i = 0; i < log_entries; i++) {
        if (strstr(log[i].url, "admin")!= NULL) {
            printf("Intrusion detected at %s from IP %s\n", log[i].date, log[i].ip);
        }
    }
}

int main() {
    analyze_log();
    detect_intrusions();
    return 0;
}