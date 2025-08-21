//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4

struct thread_data {
    char *text;
    int start;
    int end;
    int *result;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *)arg;
    int i, j, count = 0;
    for (i = data->start; i < data->end; i++) {
        for (j = 0; j < data->result[i]; j++) {
            if (data->text[i] == getchar()) {
                count++;
            }
        }
    }
    *data->result = count;
    pthread_exit(NULL);
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    int result[strlen(text)];
    struct thread_data data[NUM_THREADS];

    pthread_t threads[NUM_THREADS];

    int i, start = 0, end = 0;
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].text = text;
        data[i].result = &result[i];
        end += strlen(text) / NUM_THREADS;
        data[i].start = start;
        data[i].end = end;
        start = end;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)&data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_count = 0;
    for (i = 0; i < strlen(text); i++) {
        total_count += result[i];
    }

    printf("Total number of characters typed correctly: %d\n", total_count);
    printf("Your typing speed is: %f characters per second\n", total_count / (float)time(NULL));

    return 0;
}