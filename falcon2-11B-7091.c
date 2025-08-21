//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int id;
    char name[50];
    int age;
} Customer;

pthread_mutex_t mutex;

void* customerThread(void* param) {
    Customer* customer = (Customer*)param;
    printf("Thread %d is processing customer %d (%s)\n", 
           pthread_self(), customer->id, customer->name);
    sleep(1);
    printf("Thread %d is done processing customer %d (%s)\n", 
           pthread_self(), customer->id, customer->name);
    return NULL;
}

void* roomThread(void* param) {
    Customer* customer = (Customer*)param;
    printf("Thread %d is processing room %d (%s)\n", 
           pthread_self(), customer->id, customer->name);
    sleep(1);
    printf("Thread %d is done processing room %d (%s)\n", 
           pthread_self(), customer->id, customer->name);
    return NULL;
}

int main() {
    pthread_t customerThreadId, roomThreadId;
    Customer customers[5] = {
        {"Customer 1", 30, 0},
        {"Customer 2", 40, 1},
        {"Customer 3", 50, 2},
        {"Customer 4", 60, 3},
        {"Customer 5", 70, 4}
    };
    int numCustomers = sizeof(customers) / sizeof(Customer);

    pthread_mutex_init(&mutex, NULL);

    // Create customer thread
    pthread_create(&customerThreadId, NULL, customerThread, &customers[0]);
    for (int i = 1; i < numCustomers; i++) {
        pthread_create(&customerThreadId, NULL, customerThread, &customers[i]);
    }

    // Create room thread
    pthread_create(&roomThreadId, NULL, roomThread, &customers[0]);
    for (int i = 1; i < numCustomers; i++) {
        pthread_create(&roomThreadId, NULL, roomThread, &customers[i]);
    }

    pthread_join(customerThreadId, NULL);
    pthread_join(roomThreadId, NULL);

    pthread_mutex_destroy(&mutex);
    return 0;
}