//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024
#define MAX_USERNAMES 100

typedef struct {
    char ip[16];
    char username[32];
    char timestamp[32];
    char action[32];
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void add_log_entry(char* ip, char* username, char* action) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Log is full! Cannot add more entries.\n");
        return;
    }

    strcpy(log[num_log_entries].ip, ip);
    strcpy(log[num_log_entries].username, username);
    strcpy(log[num_log_entries].action, action);

    time_t now = time(NULL);
    strftime(log[num_log_entries].timestamp, 32, "%Y-%m-%d %H:%M:%S", localtime(&now));

    num_log_entries++;
}

void print_log() {
    printf("Log:\n");
    for (int i = 0; i < num_log_entries; i++) {
        printf("%s - %s - %s - %s\n", log[i].ip, log[i].username, log[i].timestamp, log[i].action);
    }
}

int main() {
    char ip[16];
    char username[32];
    char action[32];

    while (1) {
        printf("Enter IP address: ");
        scanf("%s", ip);

        printf("Enter username: ");
        scanf("%s", username);

        printf("Enter action (login/logout): ");
        scanf("%s", action);

        add_log_entry(ip, username, action);
    }

    return 0;
}