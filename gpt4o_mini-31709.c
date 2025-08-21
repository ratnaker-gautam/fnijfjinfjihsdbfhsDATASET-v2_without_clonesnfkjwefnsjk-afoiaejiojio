//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 4
#define DATA_SIZE 100

typedef struct {
    int thread_id;
    char *data_packets;
    int start_index;
    int end_index;
    int redundancy_count;
} ThreadData;

void *calculate_redundancy(void *arg) {
    ThreadData *thread_data = (ThreadData *)arg;
    int redundancy = 0;
    
    // Loop through the assigned data packets to compute redundancy
    for (int i = thread_data->start_index; i < thread_data->end_index; i++) {
        if (thread_data->data_packets[i] == '1') {
            redundancy++;
        }
    }

    // Store the calculated redundancy count in the thread data
    thread_data->redundancy_count = redundancy;
    return NULL;
}

int main() {
    char data_packets[DATA_SIZE];
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    // Initialize the data_packets with random '0's and '1's
    for (int i = 0; i < DATA_SIZE; i++) {
        data_packets[i] = rand() % 2 == 0 ? '0' : '1';
    }

    // Print the initial data packets
    printf("Data Packets: ");
    for (int i = 0; i < DATA_SIZE; i++) {
        printf("%c", data_packets[i]);
    }
    printf("\n");

    // Create threads and assign them tasks
    int segment_size = DATA_SIZE / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].data_packets = data_packets;
        thread_data[i].start_index = i * segment_size;
        thread_data[i].end_index = (i + 1) * segment_size;
        thread_data[i].redundancy_count = 0;
        
        pthread_create(&threads[i], NULL, calculate_redundancy, (void *)&thread_data[i]);
    }

    // Join threads and calculate the total redundancy
    int total_redundancy = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_redundancy += thread_data[i].redundancy_count;
    }

    // Print the total redundancy
    printf("Total Redundancy (Number of '1's): %d\n", total_redundancy);
    
    return 0;
}