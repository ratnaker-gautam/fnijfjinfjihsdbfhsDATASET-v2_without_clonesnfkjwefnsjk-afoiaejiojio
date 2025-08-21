//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define QUEUE_SIZE 1000

typedef struct {
    int data;
    struct node* next;
} node_t;

typedef struct {
    node_t* head;
    node_t* tail;
} queue_t;

queue_t queue;
pthread_mutex_t mutex;

void init_queue() {
    queue.head = NULL;
    queue.tail = NULL;
    pthread_mutex_init(&mutex, NULL);
}

void enqueue(int data) {
    node_t* new_node = (node_t*) malloc(sizeof(node_t));

    if (new_node == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }

    new_node->data = data;
    new_node->next = NULL;

    pthread_mutex_lock(&mutex);

    if (queue.tail == NULL) {
        queue.head = new_node;
        queue.tail = new_node;
    } else {
        queue.tail->next = new_node;
        queue.tail = new_node;
    }

    pthread_mutex_unlock(&mutex);
}

int dequeue() {
    int data;
    node_t* temp_node;

    pthread_mutex_lock(&mutex);

    if (queue.head == NULL) {
        printf("Error: Queue is empty\n");
        pthread_mutex_unlock(&mutex);
        return -1;
    }

    temp_node = queue.head;
    data = temp_node->data;
    queue.head = temp_node->next;

    if (queue.head == NULL)
        queue.tail = NULL;

    free(temp_node);

    pthread_mutex_unlock(&mutex);

    return data;
}

void* thread_function(void* arg) {
    int thread_id = *((int*) arg);
    int sum = 0;

    for (int i = 0; i < 100000; i++) {
        int data = dequeue();
        sum += data;
        enqueue(data * 2);
    }

    printf("Thread %d completed. Sum: %d\n", thread_id, sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    init_queue();

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}