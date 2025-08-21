//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 10
#define MAX_BUF_SIZE 1024

// Struct to hold thread data
typedef struct {
    char *buf;
    int buf_size;
    int checksum;
} thread_data_t;

// Function to calculate checksum for a buffer
void *calculate_checksum(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;
    unsigned char checksum = 0;

    for (i = 0; i < data->buf_size; i++) {
        checksum += data->buf[i];
    }

    data->checksum = checksum;

    return NULL;
}

// Function to print thread results
void print_results(thread_data_t *data, int num_threads) {
    int i;

    printf("Checksums:\n");
    for (i = 0; i < num_threads; i++) {
        printf("Thread %d: %04x\n", i, data[i].checksum);
    }
}

int main() {
    char input_buf[MAX_BUF_SIZE];
    int input_buf_size;
    thread_data_t threads[MAX_THREADS];
    pthread_t threads_id[MAX_THREADS];
    int num_threads, i;

    // Read input buffer from user
    printf("Enter input buffer (max %d bytes): ", MAX_BUF_SIZE);
    fgets(input_buf, MAX_BUF_SIZE, stdin);
    input_buf_size = strlen(input_buf);

    // Initialize thread data
    num_threads = input_buf_size / MAX_BUF_SIZE;
    if (num_threads == 0) {
        num_threads = 1;
    }

    for (i = 0; i < num_threads; i++) {
        threads[i].buf = &input_buf[i * MAX_BUF_SIZE];
        threads[i].buf_size = (i == num_threads - 1)? input_buf_size % MAX_BUF_SIZE : MAX_BUF_SIZE;
        threads[i].checksum = 0;
    }

    // Create threads
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads_id[i], NULL, calculate_checksum, &threads[i]);
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads_id[i], NULL);
    }

    // Print results
    print_results(threads, num_threads);

    return 0;
}