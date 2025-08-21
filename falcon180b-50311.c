//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define MAX 10

int arr[MAX];
int top = -1;
int count = 0;

sem_t empty, full, mutex;

void init() {
    int i;
    for(i=0; i<MAX; i++) {
        arr[i] = -1;
    }
    top = -1;
    count = 0;

    sem_init(&empty, 0, MAX);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);
}

void push(int value) {
    if(top == MAX-1) {
        printf("Stack is full\n");
        return;
    }

    top++;
    arr[top] = value;
    count++;
    printf("Pushed value %d to stack\n", value);
    sleep(1);
}

void pop() {
    if(top == -1) {
        printf("Stack is empty\n");
        return;
    }

    top--;
    count--;
    printf("Popped value %d from stack\n", arr[top+1]);
    sleep(1);
}

void display() {
    int i;
    for(i=0; i<=top; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void *thread_push(void *arg) {
    int value = *(int *)arg;
    push(value);
    pthread_exit(0);
}

void *thread_pop(void *arg) {
    pop();
    pthread_exit(0);
}

void *thread_display(void *arg) {
    display();
    pthread_exit(0);
}

int main() {
    int i;
    pthread_t thread_id[3];

    init();

    for(i=0; i<3; i++) {
        switch(i) {
            case 0:
                pthread_create(&thread_id[i], NULL, thread_push, (void *)&i);
                break;
            case 1:
                pthread_create(&thread_id[i], NULL, thread_pop, NULL);
                break;
            case 2:
                pthread_create(&thread_id[i], NULL, thread_display, NULL);
                break;
        }
    }

    for(i=0; i<3; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}