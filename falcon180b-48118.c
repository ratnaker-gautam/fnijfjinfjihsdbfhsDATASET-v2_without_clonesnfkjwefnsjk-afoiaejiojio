//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000
#define MAX_LINE_SIZE 1024
#define MAX_IP_SIZE 16
#define MAX_USER_AGENT_SIZE 64

struct log_entry {
    char ip[MAX_IP_SIZE];
    char user_agent[MAX_USER_AGENT_SIZE];
    time_t timestamp;
};

struct log {
    int size;
    struct log_entry entries[MAX_LOG_SIZE];
};

void log_add_entry(struct log *log, const char *ip, const char *user_agent) {
    if (log->size >= MAX_LOG_SIZE) {
        return;
    }

    struct log_entry entry = {
       .ip = strdup(ip),
       .user_agent = strdup(user_agent),
       .timestamp = time(NULL)
    };

    log->entries[log->size++] = entry;
}

void log_print(const struct log *log) {
    for (int i = 0; i < log->size; i++) {
        printf("%s - %s @ %s\n", log->entries[i].ip, log->entries[i].user_agent, ctime(&log->entries[i].timestamp));
    }
}

int main() {
    struct log log = { 0 };

    FILE *input_file = fopen("access.log", "r");
    if (!input_file) {
        printf("Error opening input file\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, input_file)) {
        char *ip = strtok(line, " ");
        char *user_agent = strtok(NULL, " ");

        if (!ip ||!user_agent) {
            continue;
        }

        log_add_entry(&log, ip, user_agent);
    }

    fclose(input_file);

    printf("Log entries:\n");
    log_print(&log);

    return 0;
}