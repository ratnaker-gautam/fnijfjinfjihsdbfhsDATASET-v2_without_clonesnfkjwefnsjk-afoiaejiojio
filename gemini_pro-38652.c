//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4

typedef struct {
    FILE *file;
    int start_line;
    int end_line;
} thread_arg_t;

void *thread_func(void *arg) {
    thread_arg_t *args = (thread_arg_t *)arg;
    char line[1024];

    // Seek to the start line
    fseek(args->file, args->start_line, SEEK_SET);

    // Read and print lines until the end line is reached
    while (fgets(line, sizeof(line), args->file) != NULL && args->start_line < args->end_line) {
        printf("%s", line);
        args->start_line++;
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    int file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Create an array of thread arguments
    thread_arg_t thread_args[MAX_THREADS];
    int lines_per_thread = file_size / MAX_THREADS;

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i].file = file;
        thread_args[i].start_line = i * lines_per_thread;
        thread_args[i].end_line = (i + 1) * lines_per_thread;
    }

    // Create the threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_args[i]);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close the file
    fclose(file);

    return EXIT_SUCCESS;
}