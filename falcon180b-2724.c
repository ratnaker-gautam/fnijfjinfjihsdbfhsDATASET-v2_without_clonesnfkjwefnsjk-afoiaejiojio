//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <errno.h>
#include <sys/time.h>

#define MAX_THREADS 10
#define MAX_LOG_SIZE 1000

struct log_entry {
    char ip[16];
    char method[10];
    char url[50];
    char user_agent[100];
    int status_code;
    time_t timestamp;
};

pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;
struct log_entry log[MAX_LOG_SIZE];
int log_count = 0;

void log_write(struct log_entry entry) {
    pthread_mutex_lock(&log_mutex);
    if (log_count >= MAX_LOG_SIZE) {
        printf("Log is full. Dropping entry.\n");
        pthread_mutex_unlock(&log_mutex);
        return;
    }
    log[log_count++] = entry;
    pthread_mutex_unlock(&log_mutex);
}

void *thread_func(void *arg) {
    char *ip = (char *)arg;
    char method[10] = {0};
    char url[50] = {0};
    char user_agent[100] = {0};
    int status_code = 0;
    time_t timestamp = time(NULL);

    struct log_entry entry = {
       .ip = ip,
       .method = method,
       .url = url,
       .user_agent = user_agent,
       .status_code = status_code,
       .timestamp = timestamp
    };

    log_write(entry);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, rc;

    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void *)"192.168.1.1");
        if (rc) {
            printf("Error creating thread: %d\n", rc);
            exit(1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}