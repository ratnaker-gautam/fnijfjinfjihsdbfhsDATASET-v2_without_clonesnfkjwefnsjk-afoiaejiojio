//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: authentic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_NAME_LENGTH 256
#define MAX_NUM_FILES 1024
#define MAX_NUM_THREADS 8

#define NUM_THREADS 4
#define NUM_FILES 4

typedef struct {
    char *filename;
    int file_index;
    int thread_index;
} FileInfo;

typedef struct {
    pthread_t thread_id;
    int thread_index;
} ThreadInfo;

void *thread_func(void *arg) {
    FileInfo *file_info = (FileInfo *) arg;
    int thread_index = file_info->thread_index;
    char *filename = file_info->filename;
    int file_index = file_info->file_index;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Failed to open file %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Process line here
        printf("Thread %d processed line %s\n", thread_index, line);
    }

    fclose(fp);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage:./program num_threads num_files\n");
        return 1;
    }

    int num_threads = atoi(argv[1]);
    int num_files = atoi(argv[2]);

    if (num_threads <= 0 || num_threads > MAX_NUM_THREADS) {
        printf("Error: Invalid number of threads\n");
        return 1;
    }

    if (num_files <= 0 || num_files > MAX_NUM_FILES) {
        printf("Error: Invalid number of files\n");
        return 1;
    }

    char filenames[NUM_FILES][MAX_FILE_NAME_LENGTH];
    for (int i = 0; i < NUM_FILES; i++) {
        sprintf(filenames[i], "file_%d.txt", i);
    }

    FileInfo file_info[NUM_FILES];
    for (int i = 0; i < NUM_FILES; i++) {
        file_info[i].filename = filenames[i];
        file_info[i].file_index = i;
        file_info[i].thread_index = i % num_threads;
    }

    ThreadInfo thread_info[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_info[i].thread_index = i;
    }

    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &file_info[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}