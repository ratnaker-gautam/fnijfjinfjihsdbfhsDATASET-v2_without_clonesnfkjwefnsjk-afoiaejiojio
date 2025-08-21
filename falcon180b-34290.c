//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_LENGTH 50

struct log_entry {
    time_t timestamp;
    char ip[MAX_WORD_LENGTH];
    char url[MAX_WORD_LENGTH];
};

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    struct log_entry log[MAX_LOG_SIZE];
    int num_logs = 0;

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, log_file)!= NULL) {
        char *ip_start = strstr(line, " ");
        if (ip_start == NULL) {
            continue;
        }
        ip_start += 1;
        char *ip_end = strstr(ip_start, " ");
        if (ip_end == NULL) {
            continue;
        }
        *ip_end = '\0';
        strncpy(log[num_logs].ip, ip_start, MAX_WORD_LENGTH - 1);

        char *url_start = strstr(ip_end + 1, " ");
        if (url_start == NULL) {
            continue;
        }
        url_start += 1;
        char *url_end = strstr(url_start, " ");
        if (url_end == NULL) {
            continue;
        }
        *url_end = '\0';
        strncpy(log[num_logs].url, url_start, MAX_WORD_LENGTH - 1);

        struct tm timestamp;
        strptime(line, "%d/%b/%Y:%T:%z", &timestamp);
        log[num_logs].timestamp = mktime(&timestamp);
        num_logs++;

        if (num_logs >= MAX_LOG_SIZE) {
            break;
        }
    }

    fclose(log_file);

    printf("Number of logs: %d\n", num_logs);

    return 0;
}