//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LINE_LENGTH 100

int thread_count = 0;
pthread_t thread_id[MAX_THREADS];

typedef struct {
    char line[MAX_LINE_LENGTH];
    int line_num;
} LineData;

void *process_line(void *arg) {
    LineData *data = (LineData *) arg;
    printf("Thread %d processing line %d: %s\n", data->line_num, data->line_num, data->line);
    return NULL;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    LineData data;

    fp = fopen("example.c", "r");

    if (fp == NULL) {
        printf("Error: Unable to open file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        data.line_num = thread_count;
        strcpy(data.line, line);
        pthread_create(&thread_id[thread_count], NULL, process_line, &data);
        thread_count++;
        if (thread_count == MAX_THREADS) {
            for (int i = 0; i < MAX_THREADS; i++) {
                pthread_join(thread_id[i], NULL);
            }
            thread_count = 0;
        }
    }

    fclose(fp);

    for (int i = 0; i < thread_count; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}