//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 1000

int numbers[MAX_NUMBERS];
int thread_count = 0;
int thread_id[MAX_THREADS];
int number_count = 0;

void *print_numbers(void *arg) {
    int i;
    int start_index = (number_count / MAX_THREADS) * thread_id[thread_count];
    int end_index = (number_count / MAX_THREADS) * (thread_id[thread_count] + 1) - 1;

    for (i = start_index; i <= end_index; i++) {
        printf("%d ", numbers[i]);
    }

    pthread_exit(NULL);
}

void add_number(int num) {
    if (number_count >= MAX_NUMBERS) {
        printf("Error: Maximum number of numbers reached.\n");
        exit(1);
    }

    numbers[number_count++] = num;
}

int main() {
    int i, num;

    srand(time(NULL));

    for (i = 0; i < 2; i++) {
        add_number(i);
    }

    for (i = 2; i < MAX_NUMBERS; i++) {
        num = rand() % 100;
        add_number(num);
    }

    printf("Fibonacci sequence:\n");

    for (i = 0; i < MAX_THREADS; i++) {
        thread_id[i] = i;
        pthread_create(&thread_id[i], NULL, print_numbers, NULL);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}