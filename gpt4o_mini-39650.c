//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_JOBS 10

typedef struct {
    int jobId;
    int duration;
    int deadline;
} Job;

Job jobs[MAX_JOBS];
int jobCount = 0;
pthread_mutex_t lock;

void* scheduleJobs(void* arg) {
    int totalTime = 0;
    int completedJobs = 0;

    // Sort jobs based on their deadlines (greedy choice)
    for(int i = 0; i < jobCount - 1; i++) {
        for(int j = i + 1; j < jobCount; j++) {
            if(jobs[i].deadline > jobs[j].deadline) {
                Job temp = jobs[i];
                jobs[i] = jobs[j];
                jobs[j] = temp;
            }
        }
    }

    // Allocate time for each job if it can be completed by its deadline
    for(int i = 0; i < jobCount; i++) {
        if(totalTime + jobs[i].duration <= jobs[i].deadline) {
            totalTime += jobs[i].duration;
            completedJobs++;
            printf("Job %d completed. Duration: %d, Deadline: %d\n", 
                   jobs[i].jobId, jobs[i].duration, jobs[i].deadline);
        }
        else {
            printf("Job %d skipped. Duration: %d, Deadline: %d\n", 
                   jobs[i].jobId, jobs[i].duration, jobs[i].deadline);
        }
        sleep(1); // Simulate asynchronous delay
    }

    printf("Total completed jobs: %d\n", completedJobs);

    return NULL;
}

void addJob(int id, int duration, int deadline) {
    pthread_mutex_lock(&lock);
    if (jobCount < MAX_JOBS) {
        jobs[jobCount].jobId = id;
        jobs[jobCount].duration = duration;
        jobs[jobCount].deadline = deadline;
        jobCount++;
    } else {
        printf("Maximum job limit reached!\n");
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    pthread_mutex_init(&lock, NULL);
    pthread_t schedulerThread;

    // Adding jobs with varying durations and deadlines
    addJob(1, 4, 10);
    addJob(2, 1, 2);
    addJob(3, 2, 5);
    addJob(4, 3, 8);
    addJob(5, 2, 7);
    addJob(6, 1, 1);
    addJob(7, 5, 15);
    addJob(8, 4, 12);
    addJob(9, 3, 9);
    addJob(10, 6, 20);

    // Start job scheduling in asynchronous manner
    pthread_create(&schedulerThread, NULL, scheduleJobs, NULL);
    pthread_join(schedulerThread, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}