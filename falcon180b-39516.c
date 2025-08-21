//Falcon-180B DATASET v1.0 Category: Sorting ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 1000000

int numbers[MAX_NUMBERS];
int num_threads;

void *sort(void *arg) {
    int thread_id = *(int *) arg;
    int start_index = thread_id * (MAX_NUMBERS / MAX_THREADS);
    int end_index = (thread_id + 1) * (MAX_NUMBERS / MAX_THREADS) - 1;

    for (int i = start_index; i <= end_index; i++) {
        for (int j = i + 1; j <= end_index; j++) {
            if (numbers[i] > numbers[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 1000000;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sort, (void *) &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Sorted array:\n");
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }

    return 0;
}