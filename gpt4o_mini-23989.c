//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define LOG_SIZE 10
#define THRESHOLD 3

// Log entry struct
typedef struct {
    char message[256];
    time_t timestamp;
} LogEntry;

// Shared resources
LogEntry logs[LOG_SIZE];
int log_index = 0;
pthread_mutex_t log_mutex;

// Thread function to simulate log generation
void* generate_logs(void* thread_id) {
    int id = *(int*)thread_id;
    char message[256];

    while (1) {
        sleep(rand() % 3 + 1); // Generate log every 1 to 3 seconds

        // Create a log entry
        snprintf(message, sizeof(message), "Thread %d: Access attempt %d", id, log_index + 1);
        
        pthread_mutex_lock(&log_mutex);
        
        // Store the log entry
        if (log_index < LOG_SIZE) {
            strncpy(logs[log_index].message, message, sizeof(logs[log_index].message));
            logs[log_index].timestamp = time(NULL);
            log_index++;
        } else {
            printf("Log buffer full, cannot add more logs.\n");
        }
        
        pthread_mutex_unlock(&log_mutex);
    }

    return NULL;
}

// Thread function to analyze logs
void* analyze_logs(void* arg) {
    while (1) {
        sleep(5); // Analyze every 5 seconds

        pthread_mutex_lock(&log_mutex);
        int suspicious_count = 0;

        // Analyze logs for suspicious patterns
        for (int i = 0; i < log_index; i++) {
            if (strstr(logs[i].message, "Access attempt")) {
                suspicious_count++;
            }
        }

        if (suspicious_count >= THRESHOLD) {
            printf("Suspicious activity detected! %d access attempts logged.\n", suspicious_count);
        }

        pthread_mutex_unlock(&log_mutex);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    pthread_mutex_init(&log_mutex, NULL);
    
    // Seed random number generator
    srand(time(NULL));

    // Create log generation threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, generate_logs, (void*)&thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Create a log analysis thread
    pthread_t analysis_thread;
    if (pthread_create(&analysis_thread, NULL, analyze_logs, NULL)) {
        fprintf(stderr, "Error creating analysis thread\n");
        return 1;
    }

    // Main thread waits for user input to terminate
    char command;
    do {
        printf("Press 'q' to quit...\n");
        command = getchar();
    } while (command != 'q');

    // Cleanup: Cancel threads and join
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cancel(threads[i]);
    }
    pthread_cancel(analysis_thread);
    
    pthread_mutex_destroy(&log_mutex);

    printf("Terminating the intrusion detection system...\n");

    return 0;
}