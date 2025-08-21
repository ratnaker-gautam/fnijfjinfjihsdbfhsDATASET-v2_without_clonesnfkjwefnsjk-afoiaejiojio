//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_REQUESTS 1000
#define MAX_REQUEST_LENGTH 1024

typedef struct {
    char request[MAX_REQUEST_LENGTH];
    int length;
} Request;

typedef struct {
    int index;
    char ip[16];
    int count;
} ThreadData;

void *thread_function(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i = 0;

    while (i < MAX_REQUESTS) {
        Request request;
        memset(&request, 0, sizeof(Request));

        if (read(0, &request, sizeof(Request)) <= 0) {
            break;
        }

        if (request.length > 0) {
            char *ip = strtok(request.request, " ");

            if (ip!= NULL && strlen(ip) > 0) {
                strncpy(data->ip, ip, 15);
                data->count++;
            }
        }

        i++;
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];
    int i = 0;

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].index = i;
        data[i].count = 0;
        sprintf(data[i].ip, "192.168.%d.%d", rand() % 256, rand() % 256);

        pthread_create(&threads[i], NULL, thread_function, (void *)&data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}