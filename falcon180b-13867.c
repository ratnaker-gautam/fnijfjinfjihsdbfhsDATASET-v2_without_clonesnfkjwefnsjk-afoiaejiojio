//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LINE_LENGTH 100

int thread_count = 0;
pthread_t threads[MAX_THREADS];

struct thread_data {
    int id;
    char input_line[MAX_LINE_LENGTH];
};

void *thread_func(void *data) {
    struct thread_data *tdata = (struct thread_data *) data;
    printf("Thread %d started with input: %s\n", tdata->id, tdata->input_line);
    return NULL;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    struct thread_data tdata;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (thread_count >= MAX_THREADS) {
            printf("Maximum number of threads reached\n");
            break;
        }

        strcpy(tdata.input_line, line);
        tdata.id = ++thread_count;

        pthread_create(&threads[thread_count - 1], NULL, thread_func, &tdata);
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(fp);
    return 0;
}