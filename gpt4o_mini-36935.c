//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_JOBS 10

typedef struct {
    int thread_id;
    int job_id;
} job_data_t;

pthread_mutex_t lock;
pthread_cond_t cond_var;
job_data_t job_queue[MAX_JOBS];
int job_count = 0;

void* worker_thread(void* arg) {
    int thread_id = *((int*)arg);
    while (1) {
        pthread_mutex_lock(&lock);
        while (job_count == 0) {
            pthread_cond_wait(&cond_var, &lock);
        }

        // Fetch the job from the queue
        job_data_t job = job_queue[--job_count];
        pthread_mutex_unlock(&lock);

        printf("Thread %d is processing job %d\n", thread_id, job.job_id);
        sleep(rand() % 3); // Simulating work with sleep
    }
    return NULL;
}

void submit_job(int job_id) {
    pthread_mutex_lock(&lock);
    if (job_count < MAX_JOBS) {
        job_queue[job_count++] = (job_data_t){.thread_id = job_id, .job_id = job_id};
        printf("Submitted job %d\n", job_id);
        pthread_cond_signal(&cond_var);
    } else {
        printf("Job queue is full, could not submit job %d\n", job_id);
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond_var, NULL);

    // Create worker threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1; // Assigning thread IDs
        if (pthread_create(&threads[i], NULL, worker_thread, (void*)&thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Submit jobs to the queue
    for (int i = 0; i < 30; i++) {
        submit_job(i);
        sleep(rand() % 2); // Random delay between job submissions
    }

    // Join threads (in a real application, we would want a condition to stop them safely)
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cancel(threads[i]); // Cancelling threads for demo
        pthread_join(threads[i], NULL); // Joining threads
    }

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond_var);
    
    printf("All threads have completed processing.\n");
    return 0;
}