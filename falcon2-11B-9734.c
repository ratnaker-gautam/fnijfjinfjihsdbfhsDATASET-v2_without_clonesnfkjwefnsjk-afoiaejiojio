//Falcon2-11B DATASET v1.0 Category: Word Count Tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LEN 100000

char* read_file(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char* buffer = (char*)malloc(MAX_LEN);
    if (buffer == NULL) {
        perror("Error allocating memory");
        exit(1);
    }

    int c;
    while ((c = fgetc(fp))!= EOF) {
        if (c == '\n') {
            buffer[strlen(buffer) - 1] = '\0';
            break;
        }
        buffer[strlen(buffer)] = c;
    }

    fclose(fp);
    return buffer;
}

void* thread_func(void* arg) {
    char* filename = (char*)arg;
    char* words = read_file(filename);

    int i = 0;
    while (words[i]!= '\0') {
        i++;
    }

    printf("Thread %d: The file contains %d words.\n", pthread_self(), i);

    free(words);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[10];
    int num_threads = 10;

    char* filename = "input.txt";
    char** filenames = (char**)malloc(num_threads * sizeof(char*));
    if (filenames == NULL) {
        perror("Error allocating memory");
        exit(1);
    }

    for (int i = 0; i < num_threads; i++) {
        filenames[i] = strdup(filename);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, filenames[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(filenames);
    return 0;
}