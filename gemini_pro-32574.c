//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: light-weight
#include <stdint.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

// Atomically swap the value of a pointer.
_Atomic(void *) atomic_ptr_swap(_Atomic(void *) *ptr, void *newval) {
    return atomic_exchange(ptr, newval);
}

// A concurrent, lock-free single-producer, multiple-consumer queue.
struct concurrent_queue {
    size_t head;
    size_t tail;
    size_t capacity;
    _Atomic(void *) elements[0];
};

// Create a new concurrent queue with the given capacity.
struct concurrent_queue *concurrent_queue_new(size_t capacity) {
    struct concurrent_queue *queue = malloc(sizeof(struct concurrent_queue) + sizeof(void *) * capacity);
    queue->head = 0;
    queue->tail = 0;
    queue->capacity = capacity;
    return queue;
}

// Enqueue an element into the queue.
bool concurrent_queue_enqueue(struct concurrent_queue *queue, void *element) {
    size_t next_tail = (queue->tail + 1) % queue->capacity;
    if (next_tail == queue->head) {
        return false;  // Queue is full.
    }
    atomic_ptr_swap(&queue->elements[queue->tail], element);
    queue->tail = next_tail;
    return true;
}

// Dequeue an element from the queue.
void *concurrent_queue_dequeue(struct concurrent_queue *queue) {
    if (queue->head == queue->tail) {
        return NULL;  // Queue is empty.
    }
    void *element = atomic_ptr_swap(&queue->elements[queue->head], NULL);
    queue->head = (queue->head + 1) % queue->capacity;
    return element;
}

// Destroy the queue and free its memory.
void concurrent_queue_destroy(struct concurrent_queue *queue) {
    free(queue);
}

// Example usage: a multi-threaded producer and consumer.
int main() {
    struct concurrent_queue *queue = concurrent_queue_new(10);

    // Producer thread.
    void *producer(void *arg) {
        for (int i = 0; i < 10000; i++) {
            concurrent_queue_enqueue(queue, (void *)i);
        }
        return NULL;
    }

    // Consumer thread.
    void *consumer(void *arg) {
        while (true) {
            void *element = concurrent_queue_dequeue(queue);
            if (element == NULL) {
                break;  // Queue is empty.
            }
            // Process the element.
        }
        return NULL;
    }

    pthread_t producer_thread;
    pthread_t consumer_thread;
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    concurrent_queue_destroy(queue);
    return 0;
}