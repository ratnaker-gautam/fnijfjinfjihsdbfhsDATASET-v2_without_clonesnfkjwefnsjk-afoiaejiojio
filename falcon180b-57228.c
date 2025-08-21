//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    FILE *fp;
    int line_count;
} thread_data_t;

void *count_lines(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char line[MAX_LINE_LENGTH];
    int count = 0;

    while (fgets(line, MAX_LINE_LENGTH, data->fp)!= NULL) {
        count++;
    }

    data->line_count = count;

    return NULL;
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].filename = argv[1];
        data[i].fp = fp;
        data[i].line_count = 0;

        pthread_create(&threads[i], NULL, count_lines, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total number of lines in %s: %d\n", argv[1], data[0].line_count);

    fclose(fp);

    return 0;
}