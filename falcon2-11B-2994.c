//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 4
#define MAX_JOBS 10

typedef struct {
    int job_id;
    int start_time;
    int end_time;
} Job;

pthread_mutex_t mutex;

void* job_thread(void* arg) {
    Job* job = (Job*)arg;
    printf("Job %d started at %d\n", job->job_id, job->start_time);
    sleep(job->end_time - job->start_time);
    printf("Job %d ended at %d\n", job->job_id, job->end_time);
    pthread_mutex_lock(&mutex);
    printf("Job %d is done\n", job->job_id);
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));

    pthread_mutex_init(&mutex, NULL);

    Job jobs[MAX_JOBS];
    for (int i = 0; i < MAX_JOBS; i++) {
        jobs[i].job_id = i;
        jobs[i].start_time = rand() % (MAX_JOBS * 3) + 1;
        jobs[i].end_time = rand() % (MAX_JOBS * 3) + jobs[i].start_time + 1;
    }

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, job_thread, (void*)&jobs[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}