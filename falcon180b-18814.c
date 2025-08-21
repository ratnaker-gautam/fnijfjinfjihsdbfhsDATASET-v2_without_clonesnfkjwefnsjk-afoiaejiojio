//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_PROCESSES 5
#define MAX_WAIT_TIME 10

int queue[MAX_PROCESSES];
int front = 0, rear = -1;
int count = 0;

void enqueue(int process_id) {
    count++;
    if (front == 0 || front == MAX_PROCESSES - 1) {
        front = 0;
        rear = (rear + 1) % MAX_PROCESSES;
    } else {
        front++;
    }
    queue[rear] = process_id;
    printf("Process %d enqueued\n", process_id);
}

int dequeue() {
    int process_id;
    if (front == -1 || front == rear) {
        printf("Queue is empty\n");
        return -1;
    }
    process_id = queue[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front++;
    }
    count--;
    printf("Process %d dequeued\n", process_id);
    return process_id;
}

void *process(void *param) {
    int process_id = (int) param;
    int wait_time = rand() % MAX_WAIT_TIME;
    printf("Process %d is waiting for %d seconds\n", process_id, wait_time);
    sleep(wait_time);
    printf("Process %d has finished execution\n", process_id);
    return NULL;
}

int main() {
    pthread_t thread_id[MAX_PROCESSES];
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_PROCESSES; i++) {
        enqueue(i);
        pthread_create(&thread_id[i], NULL, process, (void *) i);
        sleep(1);
    }
    for (i = 0; i < MAX_PROCESSES; i++) {
        pthread_join(thread_id[i], NULL);
    }
    return 0;
}