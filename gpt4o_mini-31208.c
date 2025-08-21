//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4
#define BUFFER_SIZE 1024
#define MAX_SUMMARY_LINES 10

typedef struct {
    char *text_chunk;
    size_t length;
    int thread_id;
} ThreadData;

char summary[MAX_SUMMARY_LINES][BUFFER_SIZE];
int summary_count = 0;
pthread_mutex_t mutex;

void *process_text(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    char *token;
    char *text_copy = strdup(data->text_chunk);
    token = strtok(text_copy, " .!?");

    while (token != NULL && summary_count < MAX_SUMMARY_LINES) {
        // Mimic some processing logic
        if (strlen(token) > 4) { // Save longer words as part of summary
            pthread_mutex_lock(&mutex);
            snprintf(summary[summary_count++], BUFFER_SIZE, "Thread %d: %s", data->thread_id, token);
            pthread_mutex_unlock(&mutex);
        }
        token = strtok(NULL, " .!?");
    }
    free(text_copy);
    return NULL;
}

void read_file_chunks(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("File opening failed");
        return;
    }

    char buffer[BUFFER_SIZE];
    int line_count = 0;
    ThreadData thread_data[MAX_THREADS];
    pthread_t threads[MAX_THREADS];

    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        // Distributing lines among threads
        int thread_id = line_count % MAX_THREADS;
        thread_data[thread_id].text_chunk = buffer;
        thread_data[thread_id].length = strlen(buffer);
        thread_data[thread_id].thread_id = thread_id;

        // Create a thread for processing
        pthread_create(&threads[thread_id], NULL, process_text, (void *)&thread_data[thread_id]);

        // If all threads are busy, wait for them to finish
        if (thread_id == MAX_THREADS - 1) {
            for (int i = 0; i < MAX_THREADS; i++) {
                pthread_join(threads[i], NULL);
            }
        }
        
        line_count++;
    }
    
    // Join remaining threads
    for (int i = 0; i < line_count % MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    pthread_mutex_init(&mutex, NULL);
    read_file_chunks(argv[1]);
    
    printf("Summary of text:\n");
    for (int i = 0; i < summary_count; i++) {
        printf("%s\n", summary[i]);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}