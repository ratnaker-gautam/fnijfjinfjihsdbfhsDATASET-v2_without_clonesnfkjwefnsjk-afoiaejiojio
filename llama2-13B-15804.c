//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <inttypes.h>

#define N 10000

struct thread_data {
    int id;
    int start;
    int end;
    int iter;
};

void *thread_func(void *data) {
    struct thread_data *td = data;
    int i;
    for (i = td->start; i <= td->end; i++) {
        if (i % 2 == 0) {
            printf("Hello from thread %d at %d\n", td->id, i);
        }
    }
    return NULL;
}

int main(void) {
    int i;
    struct thread_data td[N];
    pthread_t threads[N];

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        td[i].id = i;
        td[i].start = i * 2;
        td[i].end = (i * 2) + 1;
        td[i].iter = 10;
    }

    for (i = 0; i < N; i++) {
        pthread_create(&threads[i], NULL, thread_func, &td[i]);
    }

    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}