//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 2
#define MAX_REQUESTS 100

typedef struct {
    double celsius;
    double fahrenheit;
    int thread_id;
} Request;

void *convert_thread(void *arg) {
    Request *request = (Request *) arg;
    double celsius = request->celsius;
    double fahrenheit = (celsius * 9/5) + 32;
    printf("Thread %d: %.2f C = %.2f F\n", request->thread_id, celsius, fahrenheit);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_id;
    Request requests[MAX_REQUESTS];
    int num_requests = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, convert_thread, NULL);
    }

    while (num_requests < MAX_REQUESTS) {
        printf("Enter temperature in Celsius (or type 'exit' to quit): ");
        scanf("%lf", &requests[num_requests].celsius);

        if (strcmp(requests[num_requests].celsius, "exit") == 0) {
            break;
        }

        thread_id = num_requests % NUM_THREADS;
        requests[num_requests].thread_id = thread_id;
        num_requests++;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}