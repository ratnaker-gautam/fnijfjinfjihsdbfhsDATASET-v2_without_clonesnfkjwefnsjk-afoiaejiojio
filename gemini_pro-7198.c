//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Log file name
#define LOG_FILE "log.txt"

// Maximum number of log lines per thread
#define MAX_LOG_LINES 1000

// Structure representing a log line
typedef struct {
    int thread_id;
    char *line;
} log_line_t;

// Queue to store log lines
typedef struct {
    int head, tail;
    int count;
    log_line_t *items[MAX_LOG_LINES];
} queue_t;

// Initialize a queue
void queue_init(queue_t *queue) {
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
}

// Enqueue a log line into a queue
int queue_enqueue(queue_t *queue, log_line_t *item) {
    if (queue->count == MAX_LOG_LINES) {
        return -1;
    }

    queue->items[queue->tail] = item;
    queue->tail = (queue->tail + 1) % MAX_LOG_LINES;
    queue->count++;

    return 0;
}

// Dequeue a log line from a queue
log_line_t *queue_dequeue(queue_t *queue) {
    if (queue->count == 0) {
        return NULL;
    }

    log_line_t *item = queue->items[queue->head];
    queue->head = (queue->head + 1) % MAX_LOG_LINES;
    queue->count--;

    return item;
}

// Log line processing function
void *log_line_process(void *arg) {
    queue_t *queue = (queue_t *)arg;

    while (1) {
        // Dequeue a log line from the queue
        log_line_t *log_line = queue_dequeue(queue);

        // Check if the queue is empty
        if (log_line == NULL) {
            break;
        }

        // Process the log line
        printf("Thread %d: %s\n", log_line->thread_id, log_line->line);

        // Free the log line
        free(log_line->line);
        free(log_line);
    }

    return NULL;
}

// Main function
int main() {
    // Open the log file
    FILE *log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Initialize the queue
    queue_t queue;
    queue_init(&queue);

    // Create a thread pool
    pthread_t threads[8];

    // Start the threads
    for (int i = 0; i < 8; i++) {
        pthread_create(&threads[i], NULL, log_line_process, &queue);
    }

    // Read log lines from the file
    char line[1024];
    while (fgets(line, sizeof(line), log_file)) {
        // Create a log line
        log_line_t *log_line = malloc(sizeof(log_line_t));
        log_line->thread_id = pthread_self();
        log_line->line = strdup(line);

        // Enqueue the log line into the queue
        queue_enqueue(&queue, log_line);
    }

    // Close the log file
    fclose(log_file);

    // Join the threads
    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}