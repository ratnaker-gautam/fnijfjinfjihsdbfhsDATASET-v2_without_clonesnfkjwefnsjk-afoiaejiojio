//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>

#define MAX_LOGS 1000
#define MAX_LOG_SIZE 1024
#define SLEEP_SEC 5

#define LOG_FILE "/var/log/syslog"

typedef struct {
    char data[MAX_LOG_SIZE];
    int size;
} log_t;

log_t logs[MAX_LOGS];
int log_count = 0;

void *monitor_thread(void *arg) {
    FILE *fp;
    char buf[MAX_LOG_SIZE];
    int i;

    fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }

    while (1) {
        fseek(fp, -MAX_LOG_SIZE, SEEK_END);
        fread(buf, 1, MAX_LOG_SIZE, fp);

        for (i = 0; i < MAX_LOGS; i++) {
            if (logs[i].size == 0) {
                strcpy(logs[i].data, buf);
                logs[i].size = strlen(buf);
                break;
            }
        }

        if (i == MAX_LOGS) {
            printf("Log buffer full\n");
        }

        usleep(SLEEP_SEC * 1000000);
    }

    fclose(fp);
    return NULL;
}

int main() {
    int i;
    pthread_t thread_id;

    printf("Starting intrusion detection system...\n");

    pthread_create(&thread_id, NULL, monitor_thread, NULL);

    while (1) {
        for (i = 0; i < MAX_LOGS; i++) {
            if (logs[i].size > 0) {
                printf("Log entry %d: %s\n", i, logs[i].data);
            }
        }

        usleep(SLEEP_SEC * 1000000);
    }

    return 0;
}