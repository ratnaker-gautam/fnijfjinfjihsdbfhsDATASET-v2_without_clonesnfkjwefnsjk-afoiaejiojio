//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>

#define CPU_LOAD_PATH "/proc/stat"
#define SAMPLE_INTERVAL 1 // Interval in seconds
#define BUFFER_SIZE 256
#define NUM_THREADS 5

typedef struct {
    double load;
    time_t timestamp;
} CpuLoad;

CpuLoad cpu_load_data[NUM_THREADS];
pthread_mutex_t lock;

void *monitor_cpu_load(void *arg) {
    while (1) {
        FILE *fp = fopen(CPU_LOAD_PATH, "r");
        if (!fp) {
            perror("Failed to open /proc/stat");
            pthread_exit(NULL);
        }

        char buffer[BUFFER_SIZE];
        fgets(buffer, BUFFER_SIZE, fp);
        fclose(fp);

        char *token = strtok(buffer, " ");
        int cpu_values[10] = {0};
        int i = 0;

        // Skip the first field "cpu"
        while (token != NULL && i < 10) {
            if (i > 0) {
                cpu_values[i - 1] = atoi(token);
            }
            token = strtok(NULL, " ");
            i++;
        }

        // Calculate total and idle time
        int total_user = cpu_values[0];
        int total_nice = cpu_values[1];
        int total_system = cpu_values[2];
        int total_idle = cpu_values[3];
        int total_iowait = cpu_values[4];
        int total_irq = cpu_values[5];
        int total_softirq = cpu_values[6];
        int total_steal = cpu_values[7];
        int total_guest = cpu_values[8];
        int total_guest_nice = cpu_values[9];

        int total_time = total_user + total_nice + total_system + total_idle +
                         total_iowait + total_irq + total_softirq + total_steal +
                         total_guest + total_guest_nice;

        int idle_time = total_idle + total_iowait;
        double usage = 100.0 * (total_time - idle_time) / total_time;

        time(&cpu_load_data[(intptr_t)arg].timestamp);
        pthread_mutex_lock(&lock);
        cpu_load_data[(intptr_t)arg].load = usage;
        pthread_mutex_unlock(&lock);

        sleep(SAMPLE_INTERVAL);
    }
}

void display_cpu_loads() {
    while (1) {
        sleep(5);
        pthread_mutex_lock(&lock);
        printf("CPU Usage Data:\n");
        for (int i = 0; i < NUM_THREADS; i++) {
            printf("Thread %d - Load: %.2f%% at %s", i,
                   cpu_load_data[i].load,
                   ctime(&cpu_load_data[i].timestamp));
        }
        pthread_mutex_unlock(&lock);
        printf("\n");
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);

    // Create threads to monitor CPU load
    for (int i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_create(&threads[i], NULL, monitor_cpu_load, (void *)(intptr_t)i);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Start displaying CPU loads
    display_cpu_loads();

    // Cleanup
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}