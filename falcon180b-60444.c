//Falcon-180B DATASET v1.0 Category: Text processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1000

char buffer[BUFFER_SIZE];
int buffer_index = 0;

void *thread_func(void *arg) {
    char *input_file = (char *) arg;
    FILE *fp;

    fp = fopen(input_file, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", input_file);
        return NULL;
    }

    char ch;
    while ((ch = fgetc(fp))!= EOF) {
        if (buffer_index >= BUFFER_SIZE - 1) {
            printf("Buffer is full. Cannot add more characters.\n");
            break;
        }
        buffer[buffer_index++] = ch;
    }

    fclose(fp);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage:./program input_file1 input_file2...\n");
        return -1;
    }

    pthread_t threads[MAX_THREADS];
    int num_threads = 0;

    for (int i = 2; i < argc; i++) {
        pthread_create(&threads[num_threads], NULL, thread_func, argv[i]);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished execution.\n");
    return 0;
}