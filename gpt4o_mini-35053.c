//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_CLIENTS 4
#define DATA_SIZE 16
#define THRESHOLD 100

typedef struct {
    int *data;
    int start_idx;
    int end_idx;
    int client_id;
    int *result;
} ClientData;

void *process_data(void *arg) {
    ClientData *client_data = (ClientData *)arg;
    int sum = 0;

    for (int i = client_data->start_idx; i < client_data->end_idx; i++) {
        sum += client_data->data[i];
    }

    if (sum > THRESHOLD) {
        printf("Client %d: Sum of data from index %d to %d exceeds threshold: %d\n",
               client_data->client_id, client_data->start_idx, client_data->end_idx, sum);
        *(client_data->result) = sum;
    } else {
        printf("Client %d: Sum of data from index %d to %d is below threshold: %d\n",
               client_data->client_id, client_data->start_idx, client_data->end_idx, sum);
        *(client_data->result) = 0; // No significant data
    }
    
    pthread_exit(NULL);
}

int main() {
    int data[DATA_SIZE] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 110, 120, 130, 140, 150, 160, 170};
    pthread_t clients[NUM_CLIENTS];
    ClientData client_data[NUM_CLIENTS];
    int results[NUM_CLIENTS] = {0};
    int chunk_size = DATA_SIZE / NUM_CLIENTS;

    // Create and execute client data processing threads
    for (int i = 0; i < NUM_CLIENTS; i++) {
        client_data[i].data = data;
        client_data[i].start_idx = i * chunk_size;
        client_data[i].end_idx = (i + 1) * chunk_size;
        client_data[i].client_id = i + 1;
        client_data[i].result = &results[i];

        pthread_create(&clients[i], NULL, process_data, (void *)&client_data[i]);
    }

    // Wait for all client threads to finish
    for (int i = 0; i < NUM_CLIENTS; i++) {
        pthread_join(clients[i], NULL);
    }

    // Aggregate results from clients
    int total_significant_sum = 0;
    for (int i = 0; i < NUM_CLIENTS; i++) {
        if (results[i] > 0) {
            total_significant_sum += results[i];
        }
    }

    printf("Total significant sum from all clients: %d\n", total_significant_sum);

    return 0;
}