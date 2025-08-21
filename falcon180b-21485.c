//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MAX_LOG_SIZE 1000
#define MAX_THREADS 10

typedef struct {
    char message[1024];
    time_t timestamp;
    int thread_id;
} log_entry;

typedef struct {
    FILE *file;
    pthread_mutex_t lock;
    int count;
} log_context;

log_context context;

void init_log() {
    context.file = fopen("event_log.txt", "a+");
    if (context.file == NULL) {
        printf("Failed to open event_log.txt\n");
        exit(1);
    }
    context.count = 0;
    pthread_mutex_init(&context.lock, NULL);
}

void log_message(int thread_id, const char *message) {
    pthread_mutex_lock(&context.lock);
    if (context.count >= MAX_LOG_SIZE) {
        pthread_mutex_unlock(&context.lock);
        return;
    }
    context.count++;
    log_entry entry;
    strcpy(entry.message, message);
    entry.timestamp = time(NULL);
    entry.thread_id = thread_id;
    fprintf(context.file, "Thread %d: %s\n", entry.thread_id, entry.message);
    fflush(context.file);
    pthread_mutex_unlock(&context.lock);
}

void *thread_function(void *arg) {
    int thread_id = *(int *) arg;
    for (int i = 0; i < 10; i++) {
        char message[1024];
        sprintf(message, "Thread %d iteration %d", thread_id, i);
        log_message(thread_id, message);
        sleep(1);
    }
    return NULL;
}

int main() {
    init_log();
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    fclose(context.file);
    return 0;
}