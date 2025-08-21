//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LOG_SIZE 1000000

typedef struct LogEntry {
    char ip[16];
    char method[10];
    char path[100];
    int status;
} LogEntry;

typedef struct ThreadData {
    int thread_id;
    LogEntry *log_entries;
    int start_index;
    int end_index;
} ThreadData;

LogEntry log_entries[MAX_LOG_SIZE];
int log_size = 0;

void *process_log_entry(void *data) {
    ThreadData *thread_data = (ThreadData *) data;
    LogEntry *log_entry = &log_entries[thread_data->start_index];
    int i = 0;

    while (i < thread_data->end_index - thread_data->start_index) {
        printf("Thread %d processing log entry: %s %s %s %d\n",
               thread_data->thread_id,
               log_entry->ip,
               log_entry->method,
               log_entry->path,
               log_entry->status);
        log_entry++;
        i++;
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    int i = 0;
    while (i < MAX_LOG_SIZE) {
        LogEntry log_entry;
        sprintf(log_entry.ip, "192.168.1.%d", i);
        sprintf(log_entry.method, "GET");
        sprintf(log_entry.path, "/index.html");
        log_entry.status = 200;
        log_entries[i] = log_entry;
        i++;
        log_size++;
    }

    int chunk_size = log_size / MAX_THREADS;
    int remainder = log_size % MAX_THREADS;

    for (i = 0; i < MAX_THREADS; i++) {
        int start_index = i * chunk_size;
        int end_index = start_index + chunk_size - 1;

        if (i < remainder) {
            end_index++;
        }

        thread_data[i].thread_id = i + 1;
        thread_data[i].log_entries = log_entries;
        thread_data[i].start_index = start_index;
        thread_data[i].end_index = end_index;

        pthread_create(&threads[i], NULL, process_log_entry, &thread_data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}