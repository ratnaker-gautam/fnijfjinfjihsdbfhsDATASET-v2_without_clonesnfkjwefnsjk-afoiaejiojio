//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_SERVICES 5
#define MAX_RETRIES 3

typedef struct {
    int service_id;
    int retries;
} Service;

pthread_mutex_t mutex;
int boot_status = 0;

void *optimize_service(void *arg) {
    Service *service = (Service *)arg;

    for (int i = 0; i < MAX_RETRIES; i++) {
        printf("Starting optimization for service %d (Attempt %d)\n", service->service_id, i + 1);
        sleep(1); // Simulate time taken for optimization

        // Randomly determine if the optimization was successful
        if (rand() % 2 == 0) {
            pthread_mutex_lock(&mutex);
            boot_status++;
            printf("Service %d optimized successfully!\n", service->service_id);
            pthread_mutex_unlock(&mutex);
            return NULL;  // Exit if successful
        } else {
            printf("Service %d optimization failed.\n", service->service_id);
        }
    }
    printf("Service %d failed to optimize after %d attempts.\n", service->service_id, MAX_RETRIES);
    return NULL;
}

int main() {
    pthread_t threads[NUM_SERVICES];
    Service services[NUM_SERVICES];
    srand(time(NULL)); // Seed the random number generator

    pthread_mutex_init(&mutex, NULL);

    // Creating threads for each service
    for (int i = 0; i < NUM_SERVICES; i++) {
        services[i].service_id = i + 1;
        services[i].retries = MAX_RETRIES;
        pthread_create(&threads[i], NULL, optimize_service, (void *)&services[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_SERVICES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Final status of boot process
    pthread_mutex_lock(&mutex);
    if (boot_status == NUM_SERVICES) {
        printf("All services optimized successfully! Boot process completed.\n");
    } else {
        printf("%d out of %d services failed to optimize.\n", NUM_SERVICES - boot_status, NUM_SERVICES);
    }
    pthread_mutex_unlock(&mutex);

    pthread_mutex_destroy(&mutex);
    return 0;
}