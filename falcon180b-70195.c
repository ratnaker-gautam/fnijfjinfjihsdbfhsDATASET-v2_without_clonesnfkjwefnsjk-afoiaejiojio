//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 100

typedef struct {
    char ip[16];
    char method[10];
    char url[256];
    char user_agent[512];
    time_t timestamp;
} log_entry;

log_entry log[MAX_LOG_SIZE];
int num_entries = 0;

void add_log_entry(char* ip, char* method, char* url, char* user_agent) {
    strcpy(log[num_entries].ip, ip);
    strcpy(log[num_entries].method, method);
    strcpy(log[num_entries].url, url);
    strcpy(log[num_entries].user_agent, user_agent);
    log[num_entries].timestamp = time(NULL);
    num_entries++;
}

void print_log() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s - %s %s\n", log[i].ip, log[i].method, log[i].url);
    }
}

int main() {
    char input[1024];
    char ip[16];
    char method[10];
    char url[256];
    char user_agent[512];

    printf("Starting intrusion detection system...\n");

    while (fgets(input, 1024, stdin)) {
        sscanf(input, "%s %s %s %s", ip, method, url, user_agent);
        add_log_entry(ip, method, url, user_agent);

        if (num_entries >= MAX_LOG_SIZE) {
            num_entries = 0;
        }
    }

    printf("Intrusion detected!\n");
    print_log();

    return 0;
}