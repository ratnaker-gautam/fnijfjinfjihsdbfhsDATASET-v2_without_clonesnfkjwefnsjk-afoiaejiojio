//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINES 1000
#define MAX_WORD_LEN 50

struct log_line {
    char ip[16];
    char method[8];
    char url[256];
    char status[10];
};

int main() {
    FILE *fp;
    char line[512];
    int num_lines = 0;
    struct log_line log_lines[MAX_LOG_LINES];

    fp = fopen("access.log", "r");
    if (fp == NULL) {
        printf("Error: could not open access.log\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (num_lines >= MAX_LOG_LINES) {
            printf("Error: reached maximum number of log lines (%d)\n", MAX_LOG_LINES);
            break;
        }

        char *token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        strncpy(log_lines[num_lines].ip, token, sizeof(log_lines[num_lines].ip));
        token = strtok(NULL, " ");
        strncpy(log_lines[num_lines].method, token, sizeof(log_lines[num_lines].method));
        token = strtok(NULL, " ");
        strncpy(log_lines[num_lines].url, token, sizeof(log_lines[num_lines].url));
        token = strtok(NULL, " ");
        strncpy(log_lines[num_lines].status, token, sizeof(log_lines[num_lines].status));

        num_lines++;
    }

    fclose(fp);

    printf("Number of log lines: %d\n", num_lines);

    for (int i = 0; i < num_lines; i++) {
        printf("IP: %s\n", log_lines[i].ip);
        printf("Method: %s\n", log_lines[i].method);
        printf("URL: %s\n", log_lines[i].url);
        printf("Status: %s\n", log_lines[i].status);
        printf("\n");
    }

    return 0;
}