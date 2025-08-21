//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_WORK_ITEMS 10

// Work structure that holds information about work items
typedef struct {
    int id;
    int work_units;
} WorkItem;

// Shared work queue
typedef struct {
    WorkItem items[MAX_WORK_ITEMS];
    int count;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} WorkQueue;

// Global work queue
WorkQueue work_queue;

// Function to initialize the work queue
void init_work_queue(WorkQueue *queue) {
    queue->count = 0;
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->cond, NULL);
}

// Function to add work to the queue
void add_work(WorkQueue *queue, WorkItem item) {
    pthread_mutex_lock(&queue->lock);
    if (queue->count < MAX_WORK_ITEMS) {
        queue->items[queue->count++] = item;
        printf("Added work item %d with %d units of work\n", item.id, item.work_units);
        pthread_cond_signal(&queue->cond);
    } else {
        printf("Work queue is full, item %d skipped\n", item.id);
    }
    pthread_mutex_unlock(&queue->lock);
}

// Function to get work from the queue
WorkItem get_work(WorkQueue *queue) {
    WorkItem item;
    
    pthread_mutex_lock(&queue->lock);
    
    while (queue->count == 0) {
        pthread_cond_wait(&queue->cond, &queue->lock);
    }
    
    item = queue->items[--queue->count];
    printf("Worker is taking work item %d with %d units of work\n", item.id, item.work_units);
    
    pthread_mutex_unlock(&queue->lock);
    
    return item;
}

// Function for worker threads
void *worker_thread(void *arg) {
    int thread_id = *((int*)arg);
    WorkItem item;

    while (1) {
        item = get_work(&work_queue);
        
        // Simulate work being done
        printf("Worker %d is processing work item %d\n", thread_id, item.id);
        sleep(item.work_units); // Simulate variable work time
        printf("Worker %d finished work item %d\n", thread_id, item.id);
    }
    return NULL;
}

// Function to create and add work items
void create_work_items(int count) {
    for (int i = 0; i < count; i++) {
        WorkItem item = {i + 1, rand() % 3 + 1}; // Random work units between 1 and 3
        add_work(&work_queue, item);
        sleep(1);
    }
}

int main() {
    pthread_t workers[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize the work queue
    init_work_queue(&work_queue);

    // Create worker threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&workers[i], NULL, worker_thread, (void*)&thread_ids[i]);
    }

    // Create work items
    create_work_items(20);
    
    // Join worker threads (in this example, we'll never hit this point due to the infinite loop)
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(workers[i], NULL);
    }

    return 0;
}