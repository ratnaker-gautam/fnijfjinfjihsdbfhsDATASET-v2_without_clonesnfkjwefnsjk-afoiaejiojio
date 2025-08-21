//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_TASKS 10
#define TASK_DELAY 5

void* task1(void* arg) {
    int i;
    for (i = 0; i < NUM_TASKS; i++) {
        printf("Task %d\n", i);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task2(void* arg) {
    int j;
    for (j = 0; j < NUM_TASKS; j++) {
        printf("Task %d\n", j);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task3(void* arg) {
    int k;
    for (k = 0; k < NUM_TASKS; k++) {
        printf("Task %d\n", k);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task4(void* arg) {
    int l;
    for (l = 0; l < NUM_TASKS; l++) {
        printf("Task %d\n", l);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task5(void* arg) {
    int m;
    for (m = 0; m < NUM_TASKS; m++) {
        printf("Task %d\n", m);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task6(void* arg) {
    int n;
    for (n = 0; n < NUM_TASKS; n++) {
        printf("Task %d\n", n);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task7(void* arg) {
    int o;
    for (o = 0; o < NUM_TASKS; o++) {
        printf("Task %d\n", o);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task8(void* arg) {
    int p;
    for (p = 0; p < NUM_TASKS; p++) {
        printf("Task %d\n", p);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task9(void* arg) {
    int q;
    for (q = 0; q < NUM_TASKS; q++) {
        printf("Task %d\n", q);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

void* task10(void* arg) {
    int r;
    for (r = 0; r < NUM_TASKS; r++) {
        printf("Task %d\n", r);
        sleep(TASK_DELAY);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_TASKS];
    srand(time(NULL));

    for (int i = 0; i < NUM_TASKS; i++) {
        int task_num = rand() % NUM_TASKS;
        pthread_create(&threads[i], NULL, task1, (void*)task_num);
    }

    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}