//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define MAX_LINES 10000
#define MAX_THREADS 10
#define BUFFER_SIZE 1000

typedef struct {
    int thread_id;
    char line[BUFFER_SIZE];
} thread_data_t;

void *process_log_line(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;
    printf("Thread %d processing line: %s\n", thread_data->thread_id, thread_data->line);
}

int main() {
    FILE *log_file;
    char log_file_name[50] = "log.txt";
    char line[BUFFER_SIZE];
    thread_data_t thread_data[MAX_THREADS];
    pthread_t threads[MAX_THREADS];
    int num_threads = 0;
    int i;

    // Open log file for reading
    log_file = fopen(log_file_name, "r");
    if (log_file == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }

    // Read log file and distribute lines to threads
    while (fgets(line, BUFFER_SIZE, log_file)!= NULL) {
        if (num_threads >= MAX_THREADS) {
            // Wait for a thread to finish before starting a new one
            for (i = 0; i < num_threads; i++) {
                pthread_join(threads[i], NULL);
            }
        }
        strcpy(thread_data[num_threads].line, line);
        thread_data[num_threads].thread_id = num_threads + 1;
        pthread_create(&threads[num_threads], NULL, process_log_line, (void *) &thread_data[num_threads]);
        num_threads++;
    }

    // Wait for all threads to finish
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close log file
    fclose(log_file);

    return 0;
}