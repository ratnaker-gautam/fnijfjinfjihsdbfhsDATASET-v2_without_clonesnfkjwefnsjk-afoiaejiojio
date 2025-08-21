//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#define MAX_LINE_LENGTH 1024
#define MAX_LOGS 100000
#define LOG_FILE "logs.txt"
typedef struct {
    char ip[16];
    int hits;
    float avg_time;
} log_entry;
log_entry logs[MAX_LOGS];
int num_logs = 0;
void parse_log(char *line) {
    char ip[16];
    char method[8];
    char path[256];
    char status[4];
    int time;
    sscanf(line, "%s %s %s %s %d %s", ip, method, path, status, &time);
    int index = -1;
    for (int i = 0; i < num_logs; i++) {
        if (strcmp(logs[i].ip, ip) == 0) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        logs[index].hits++;
        logs[index].avg_time = (logs[index].avg_time * (num_logs - 1) + time) / num_logs;
    } else {
        strcpy(logs[num_logs].ip, ip);
        logs[num_logs].hits = 1;
        logs[num_logs].avg_time = (float)time / 1000.0;
        num_logs++;
    }
}
int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        fprintf(stderr, "Could not open log file %s\n", LOG_FILE);
        exit(1);
    }
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        parse_log(line);
    }
    fclose(fp);
    printf("IP\tHits\tAverage Time (s)\n");
    for (int i = 0; i < num_logs; i++) {
        printf("%s\t%d\t%.2f\n", logs[i].ip, logs[i].hits, logs[i].avg_time);
    }
    return 0;
}