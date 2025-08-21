//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/sysinfo.h>
#include <signal.h>

#define MAX_THREADS 5
#define SLEEP_INTERVAL 1

typedef struct {
    int id;
    float cpu_usage;
} ThreadData;

pthread_mutex_t mutex;
volatile sig_atomic_t keep_running = 1;

// Signal handler
void handle_sigint(int sig) {
    keep_running = 0;
}

// Function to calculate CPU usage
void *cpu_usage_monitor(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    while (keep_running) {
        struct sysinfo info;
        if (sysinfo(&info) == 0) {
            // Simulating CPU usage as a percentage
            data->cpu_usage = (rand() % 100) / 100.0 * info.uptime;
        }
        sleep(SLEEP_INTERVAL);
    }

    return NULL;
}

// Function to display CPU usage
void *display_usage(void *arg) {
    while (keep_running) {
        pthread_mutex_lock(&mutex);

        printf("\nCPU Usage Monitors:\n");
        for (int i = 0; i < MAX_THREADS; i++) {
            printf("Thread %d: %.2f%%\n", i + 1, ((ThreadData *)arg)[i].cpu_usage);
        }

        pthread_mutex_unlock(&mutex);
        sleep(SLEEP_INTERVAL);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];
    pthread_mutex_init(&mutex, NULL);

    signal(SIGINT, handle_sigint);

    // Create CPU usage monitor threads
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].id = i + 1;
        if (pthread_create(&threads[i], NULL, cpu_usage_monitor, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Create a thread for displaying CPU usage
    pthread_t display_thread;
    if (pthread_create(&display_thread, NULL, display_usage, thread_data) != 0) {
        perror("Failed to create display thread");
        exit(EXIT_FAILURE);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    pthread_join(display_thread, NULL);

    pthread_mutex_destroy(&mutex);
    printf("CPU usage monitoring terminated.\n");
    return 0;
}