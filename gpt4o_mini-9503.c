//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_PROCESSES 5
#define TIME_QUANTUM 2

typedef struct {
    int id;
    int burst_time;
    int remaining_time;
} Process;

Process processes[MAX_PROCESSES];
int process_count = 0;
pthread_mutex_t mutex;
pthread_cond_t cond;

void* process_execution(void* arg) {
    Process* p = (Process*) arg;

    while (p->remaining_time > 0) {
        pthread_mutex_lock(&mutex);
        printf("Process %d is running. Remaining time: %d\n", p->id, p->remaining_time);
        
        // Simulate process execution time
        int execution_time = (p->remaining_time < TIME_QUANTUM) ? p->remaining_time : TIME_QUANTUM;
        sleep(execution_time);
        p->remaining_time -= execution_time;
        
        if (p->remaining_time <= 0) {
            printf("Process %d has finished execution.\n", p->id);
        }
        
        pthread_cond_broadcast(&cond); // Signal the scheduler
        pthread_mutex_unlock(&mutex);
        
        // Sleep to simulate context switching in a round robin scheduler
        sleep(1);
    }
    return NULL;
}

void* scheduler(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Check if all processes are finished
        int all_finished = 1;
        for (int i = 0; i < process_count; i++) {
            if (processes[i].remaining_time > 0) {
                all_finished = 0; // At least one process is still running
                break;
            }
        }
        
        if (all_finished) {
            pthread_mutex_unlock(&mutex);
            break; // Exit the scheduling loop if all processes are done
        }
        
        pthread_cond_wait(&cond, &mutex); // Wait for any process to finish
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_PROCESSES];
    pthread_t sched_thread;

    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Initialize processes
    srand(time(NULL));
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].burst_time = rand() % 7 + 1; // Random burst time between 1 and 7
        processes[i].remaining_time = processes[i].burst_time;
        process_count++;
    }

    // Create processes
    for (int i = 0; i < process_count; i++) {
        pthread_create(&threads[i], NULL, process_execution, (void*)&processes[i]);
    }

    // Create the scheduler thread
    pthread_create(&sched_thread, NULL, scheduler, NULL);

    // Join all process threads
    for (int i = 0; i < process_count; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Join scheduler thread
    pthread_join(sched_thread, NULL);

    // Clean up
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    printf("All processes have finished execution.\n");
    return 0;
}