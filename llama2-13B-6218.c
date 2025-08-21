//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define CPU_SAMPLING_RATE 1000 // Hz
#define CPU_MAX_LOAD 100 // %

struct cpu_load {
    int id;
    double load;
};

static struct cpu_load cpu_loads[4]; // 4 CPU cores

void* monitor_cpu(void* arg) {
    int cpu = *(int*)arg; // CPU core ID
    struct timespec start, end;
    double load;

    while (1) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        syscall(SYS_read, 0, 0, 0, 0); // read from /dev/cpu/<cpu>/status
        clock_gettime(CLOCK_MONOTONIC, &end);
        load = (end.tv_sec - start.tv_sec) * 1000000000.0 + (end.tv_nsec - start.tv_nsec) * 1000000.0;
        load = load / CPU_SAMPLING_RATE;
        load = load * 100.0;

        // Update CPU load
        cpu_loads[cpu].load = load;

        // Check for CPU overload
        if (load > CPU_MAX_LOAD) {
            fprintf(stderr, "CPU %d overloaded (%f%%)\n", cpu, load);
        }
    }

    return NULL;
}

int main(void) {
    int i;
    pthread_t threads[4];
    sem_t sem;

    // Initialize CPU loads
    for (i = 0; i < 4; i++) {
        cpu_loads[i].load = 0;
    }

    // Create threads for each CPU core
    for (i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, monitor_cpu, (void*)i);
    }

    // Initialize semaphore for synchronization
    sem_init(&sem, 0, 0);

    // Start monitoring CPU loads
    for (i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print final CPU loads
    for (i = 0; i < 4; i++) {
        printf("CPU %d load: %f%%\n", i, cpu_loads[i].load);
    }

    return 0;
}