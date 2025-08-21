//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 10
#define MAX_NUM_OPERATIONS 1000000

// Function to perform a random operation on two integers
void perform_operation(int *num1, int *num2) {
    int operation = rand() % 4; // Randomly select an operation (addition, subtraction, multiplication, or division)
    switch (operation) {
        case 0:
            *num1 += *num2;
            break;
        case 1:
            *num1 -= *num2;
            break;
        case 2:
            *num1 *= *num2;
            break;
        case 3:
            if (*num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
                exit(1);
            }
            *num1 /= *num2;
            break;
    }
}

// Function to be executed by each thread
void *thread_function(void *param) {
    int thread_id = *(int *) param;
    int num1 = rand() % 100;
    int num2 = rand() % 100;

    int num_operations = rand() % MAX_NUM_OPERATIONS + 1; // Randomly select the number of operations to perform

    for (int i = 0; i < num_operations; i++) {
        perform_operation(&num1, &num2);
    }

    printf("Thread %d finished executing.\n", thread_id);

    return NULL;
}

int main() {
    srand(time(NULL));

    int num_threads = rand() % MAX_NUM_THREADS + 1; // Randomly select the number of threads to create

    pthread_t threads[MAX_NUM_THREADS];
    int thread_ids[MAX_NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}