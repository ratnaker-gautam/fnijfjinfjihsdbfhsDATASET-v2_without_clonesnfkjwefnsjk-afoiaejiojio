//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LOG_SIZE 10000

typedef struct {
    char ip[16];
    char action[20];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_SIZE];
int log_size = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *monitor_log(void *arg) {
    int i;
    time_t current_time;

    for (i = 0; i < MAX_LOG_SIZE; i++) {
        pthread_mutex_lock(&lock);
        if (log_size > 0) {
            current_time = time(NULL) - log[i].timestamp;
            if (current_time > 60) {
                printf("IP: %s, Action: %s, Timestamp: %s\n", log[i].ip, log[i].action, ctime(&log[i].timestamp));
            }
        }
        pthread_mutex_unlock(&lock);
        sleep(1);
    }

    return NULL;
}

void add_log_entry(char *ip, char *action) {
    pthread_mutex_lock(&lock);
    if (log_size < MAX_LOG_SIZE) {
        strcpy(log[log_size].ip, ip);
        strcpy(log[log_size].action, action);
        log[log_size].timestamp = time(NULL);
        log_size++;
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, monitor_log, NULL);
    }

    while (1) {
        add_log_entry("192.168.1.1", "Login attempt");
        add_log_entry("192.168.1.2", "File accessed");
        add_log_entry("192.168.1.3", "Login failed");
        sleep(1);
    }

    return 0;
}