//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>

#define NUM_THREADS 4

// Function to simulate CPU usage of a thread
void* simulateCPUUsage(void* args) {
    int threadId = *((int*) args);
    struct timeval start, end;
    gettimeofday(&start, NULL);
    sleep(1); // Simulate some work for 1 second
    gettimeofday(&end, NULL);
    double cpuUsage = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
    printf("[%d] CPU Usage: %f\n", threadId, cpuUsage);
    pthread_exit(NULL);
}

// Function to schedule threads on the CPU
void* scheduleThreads(void* args) {
    struct timeval start, end;
    gettimeofday(&start, NULL);
    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_t thread;
        int threadId = i;
        pthread_create(&thread, NULL, simulateCPUUsage, &threadId);
        pthread_join(thread, NULL);
    }
    gettimeofday(&end, NULL);
    double totalCPUUsage = 0;
    for (i = 0; i < NUM_THREADS; i++) {
        totalCPUUsage += (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
    }
    printf("Total CPU Usage: %f\n", totalCPUUsage);
    pthread_exit(NULL);
}

int main() {
    struct timeval start, end;
    gettimeofday(&start, NULL);
    pthread_t thread;
    pthread_create(&thread, NULL, scheduleThreads, NULL);
    pthread_join(thread, NULL);
    gettimeofday(&end, NULL);
    double totalCPUUsage = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        totalCPUUsage += (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
    }
    printf("Total CPU Usage: %f\n", totalCPUUsage);
    return 0;
}