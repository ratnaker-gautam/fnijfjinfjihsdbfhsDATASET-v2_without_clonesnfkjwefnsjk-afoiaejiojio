//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define NUM_THREADS 4
#define INTERVAL 1 // in seconds

volatile float cpu_usage[NUM_THREADS];

void *get_cpu_usage(void *threadid) {
    long tid = (long)threadid;
    FILE *fp;
    char buffer[256];
    unsigned long long idle_time, total_time, prev_idle_time = 0, prev_total_time = 0;

    while (1) {
        fp = fopen("/proc/stat", "r");
        if (fp == NULL) {
            perror("Failed to read /proc/stat");
            pthread_exit(NULL);
        }

        fgets(buffer, sizeof(buffer), fp);
        fclose(fp);

        unsigned long long user_time, nice_time, system_time, irq_time, softirq_time, steal_time;
        sscanf(buffer, "cpu %llu %llu %llu %llu %llu %llu %llu",
               &user_time, &nice_time, &system_time, &irq_time, &softirq_time, &steal_time, &idle_time);

        total_time = user_time + nice_time + system_time + irq_time + softirq_time + steal_time + idle_time;

        unsigned long long delta_idle_time = idle_time - prev_idle_time;
        unsigned long long delta_total_time = total_time - prev_total_time;

        if (delta_total_time != 0) {
            cpu_usage[tid] = 100.0 * (1.0 - (float)delta_idle_time / (float)delta_total_time);
        }

        prev_idle_time = idle_time;
        prev_total_time = total_time;

        sleep(INTERVAL);
    }
}

void display_average_usage() {
    int count = 0;
    while (1) {
        sleep(INTERVAL);
        float average_usage = 0.0;
        for (int i = 0; i < NUM_THREADS; i++) {
            average_usage += cpu_usage[i];
        }
        average_usage /= NUM_THREADS;
        printf("Average CPU Usage: %.2f%%\n", average_usage);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    long t;
    
    for (t = 0; t < NUM_THREADS; t++) {
        cpu_usage[t] = 0.0;
        int rc = pthread_create(&threads[t], NULL, get_cpu_usage, (void *)t);
        if (rc) {
            fprintf(stderr, "Error creating thread %ld: %d\n", t, rc);
            exit(EXIT_FAILURE);
        }
    }

    display_average_usage(); // Main thread also displays average usage.
   
    // Join threads, which will never happen since display_average_usage is infinite
    for (t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }
   
    return 0;
}