//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_QUEUE_SIZE 100

typedef struct {
    int data;
    struct node *next;
} node;

node *front = NULL;
node *rear = NULL;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void enqueue(int data) {
    node *new_node = (node *) malloc(sizeof(node));
    if (new_node == NULL) {
        printf("Queue is full\n");
        return;
    }
    new_node->data = data;
    new_node->next = NULL;

    pthread_mutex_lock(&mutex);
    if (rear == NULL) {
        front = new_node;
        rear = new_node;
    } else {
        rear->next = new_node;
        rear = new_node;
    }
    pthread_mutex_unlock(&mutex);
}

int dequeue() {
    int data;
    node *temp_node;

    pthread_mutex_lock(&mutex);
    if (front == NULL) {
        printf("Queue is empty\n");
        pthread_mutex_unlock(&mutex);
        return -1;
    }
    temp_node = front;
    data = temp_node->data;
    front = front->next;
    free(temp_node);

    pthread_mutex_unlock(&mutex);
    return data;
}

void *thread_function(void *arg) {
    int data;
    int i;

    for (i = 0; i < 10; i++) {
        data = rand() % 100;
        enqueue(data);
        printf("Enqueued %d\n", data);
        sleep(1);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t thread_id[10];

    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        pthread_create(&thread_id[i], NULL, thread_function, NULL);
        printf("Created thread %d\n", i);
        sleep(1);
    }

    for (i = 0; i < 10; i++) {
        pthread_join(thread_id[i], NULL);
        printf("Joined thread %d\n", i);
        sleep(1);
    }

    while (1) {
        int data = dequeue();
        if (data == -1) {
            break;
        }
        printf("Dequeued %d\n", data);
        sleep(1);
    }

    return 0;
}