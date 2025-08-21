//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: distributed
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ALERT_THRESHOLD 5
#define MAX_LOG_SIZE 1000

// Struct to hold thread info
typedef struct {
    int tid;
    pthread_t thread_id;
    int is_running;
} thread_info;

// Struct to hold alert info
typedef struct {
    int count;
    time_t timestamp;
} alert_info;

// Struct to hold log info
typedef struct {
    int size;
    char buffer[MAX_LOG_SIZE];
} log_info;

// Global vars
thread_info threads[MAX_THREADS];
alert_info alerts[MAX_ALERT_THRESHOLD];
log_info log;

// Function prototypes
void *monitor_network(void *arg);
void log_alert(int index);
void print_alerts();
void print_log();

// Main function
int main() {
    int i, j;

    // Initialize threads
    for (i = 0; i < MAX_THREADS; i++) {
        threads[i].tid = i;
        threads[i].is_running = 0;
    }

    // Start threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i].thread_id, NULL, monitor_network, (void *)&i);
    }

    // Wait for threads to finish
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i].thread_id, NULL);
    }

    return 0;
}

// Thread function
void *monitor_network(void *arg) {
    int tid = *((int *) arg);
    int count = 0;
    time_t timestamp = time(NULL);

    while (1) {
        // Simulate network traffic
        sleep(1);
        count++;

        // Check for intrusion
        if (count > MAX_ALERT_THRESHOLD) {
            log_alert(tid);
            break;
        }
    }

    return NULL;
}

// Log alert function
void log_alert(int index) {
    alerts[index].count = MAX_ALERT_THRESHOLD;
    alerts[index].timestamp = time(NULL);
}

// Print alerts function
void print_alerts() {
    int i;

    for (i = 0; i < MAX_ALERT_THRESHOLD; i++) {
        if (alerts[i].count > 0) {
            printf("Alert %d: %d packets in %ld seconds\n", i, alerts[i].count, alerts[i].timestamp - time(NULL));
        }
    }
}

// Print log function
void print_log() {
    int i;

    for (i = 0; i < log.size; i++) {
        printf("%s", log.buffer);
    }
}