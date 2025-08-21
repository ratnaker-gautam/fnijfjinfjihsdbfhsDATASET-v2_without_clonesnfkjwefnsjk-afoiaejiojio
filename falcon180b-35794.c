//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 5

int tower[N];
int top = -1;

void push(int disk) {
    if (top >= N - 1) {
        printf("Cannot push disk %d\n", disk);
        return;
    }
    top++;
    tower[top] = disk;
    printf("Pushed disk %d\n", disk);
}

void pop() {
    if (top == -1) {
        printf("Cannot pop disk\n");
        return;
    }
    top--;
    printf("Popped disk %d\n", tower[top + 1]);
}

void move(int from, int to, int aux) {
    if (from < 0 || from >= N || to < 0 || to >= N) {
        printf("Invalid peg number\n");
        return;
    }
    if (from == to) {
        printf("Cannot move disk to the same peg\n");
        return;
    }
    if (from > to) {
        for (int i = from; i > to; i--) {
            push(tower[i]);
        }
        pop();
        push(tower[from]);
    } else {
        for (int i = from; i <= to; i++) {
            push(tower[i]);
        }
        pop();
        push(tower[to]);
    }
}

void* thread_move(void* arg) {
    int from = *(int*) arg;
    int to = *(int*) arg + 1;
    int aux = *(int*) arg + 2;
    move(from, to, aux);
    pthread_exit(0);
}

int main() {
    int i;
    for (i = N - 1; i >= 0; i--) {
        push(i);
    }
    pthread_t thread_id[N - 1];
    for (i = 0; i < N - 1; i++) {
        pthread_create(&thread_id[i], NULL, thread_move, (void*) &i);
    }
    for (i = 0; i < N - 1; i++) {
        pthread_join(thread_id[i], NULL);
    }
    return 0;
}