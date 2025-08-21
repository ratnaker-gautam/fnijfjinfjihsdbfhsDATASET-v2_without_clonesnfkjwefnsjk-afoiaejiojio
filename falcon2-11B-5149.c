//Falcon2-11B DATASET v1.0 Category: Bitwise operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define N 1000

// Define a structure to hold the data
typedef struct {
    int x;
    int y;
} Data;

// Function to print data
void print_data(Data *data) {
    printf("(%d, %d)\n", data->x, data->y);
}

// Function to perform bitwise operation
void bitwise_op(Data *data, int op) {
    switch (op) {
        case 1:
            data->x ^= data->y;
            break;
        case 2:
            data->y ^= data->x;
            break;
        case 3:
            data->x &= data->y;
            break;
        case 4:
            data->y &= data->x;
            break;
        default:
            printf("Invalid operation\n");
            exit(EXIT_FAILURE);
    }
}

// Function to perform bitwise operation in parallel
void *bitwise_op_thread(void *data) {
    Data *d = (Data*)data;
    int op = *((int*)data + 1);
    bitwise_op(d, op);
    pthread_exit(NULL);
}

// Function to initialize data
void init_data(Data *data) {
    srand(time(NULL));
    data->x = rand() % 1000;
    data->y = rand() % 1000;
}

// Function to create threads
void *create_threads(void *data) {
    Data *d = (Data*)data;
    pthread_t threads[N];
    int i;
    for (i = 0; i < N; i++) {
        int op = i % 4;
        pthread_create(&threads[i], NULL, bitwise_op_thread, (void*)&d);
    }
    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }
    pthread_exit(NULL);
}

// Main function
int main(int argc, char *argv[]) {
    Data d;
    init_data(&d);
    pthread_t t;
    pthread_create(&t, NULL, create_threads, (void*)&d);
    pthread_join(t, NULL);
    print_data(&d);
    return 0;
}