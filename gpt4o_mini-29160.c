//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_JOBS 10

typedef struct {
    int job_id;
    int thread_id;
} job_t;

pthread_mutex_t job_mutex;
pthread_cond_t job_cond;

job_t job_queue[MAX_JOBS];
int job_count = 0;

void* worker_thread(void* arg) {
    int thread_id = *(int*)arg;

    while (1) {
        pthread_mutex_lock(&job_mutex);
        
        while (job_count == 0) {
            printf("Thread %d: No jobs available, waiting...\n", thread_id);
            pthread_cond_wait(&job_cond, &job_mutex);
        }

        job_t job = job_queue[--job_count];
        printf("Thread %d is processing job %d\n", thread_id, job.job_id);
        pthread_mutex_unlock(&job_mutex);

        // Simulate job processing time
        sleep(rand() % 3 + 1);
        printf("Thread %d has completed job %d\n", thread_id, job.job_id);
    }
    
    pthread_exit(NULL);
}

void* job_generator(void* arg) {
    for (int i = 0; i < MAX_JOBS; i++) {
        pthread_mutex_lock(&job_mutex);
        
        job_queue[job_count].job_id = i + 1;
        job_queue[job_count].thread_id = i % NUM_THREADS;
        job_count++;

        printf("Generated job %d\n", job_queue[job_count - 1].job_id);
        
        // Signal one of the waiting threads
        pthread_cond_signal(&job_cond);
        pthread_mutex_unlock(&job_mutex);
        
        // Simulate time taken to create a job
        sleep(rand() % 2 + 1);
    }

    // Let threads know that no more jobs will come
    pthread_mutex_lock(&job_mutex);
    job_count = 0; // signal end by empting the job queue
    pthread_cond_broadcast(&job_cond); 
    pthread_mutex_unlock(&job_mutex);
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_t generator_thread;
    int thread_ids[NUM_THREADS];

    // Initialize mutex and condition variable
    pthread_mutex_init(&job_mutex, NULL);
    pthread_cond_init(&job_cond, NULL);

    // Create worker threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, worker_thread, (void*)&thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Create job generator thread
    if (pthread_create(&generator_thread, NULL, job_generator, NULL)) {
        fprintf(stderr, "Error creating job generator thread\n");
        return 1;
    }

    // Wait for the job generator to finish
    pthread_join(generator_thread, NULL);

    // Clean up
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cancel(threads[i]); 
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&job_mutex);
    pthread_cond_destroy(&job_cond);
    
    return 0;
}