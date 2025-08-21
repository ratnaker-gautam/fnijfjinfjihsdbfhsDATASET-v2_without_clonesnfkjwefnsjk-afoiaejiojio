//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_LINES 1000

typedef struct {
    char *lines[MAX_LINES];
    int num_lines;
} ebook;

typedef struct {
    ebook *book;
    int start_line;
    int end_line;
} thread_args;

void *thread_func(void *args) {
    thread_args *arg = (thread_args *)args;

    for (int i = arg->start_line; i < arg->end_line; i++) {
        printf("%s\n", arg->book->lines[i]);
    }

    return NULL;
}

int main() {
    ebook book;
    book.num_lines = 0;

    // Read the ebook from a file
    FILE *fp = fopen("ebook.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        book.lines[book.num_lines] = strdup(line);
        book.num_lines++;
    }

    fclose(fp);

    // Create a thread pool to read the ebook
    int num_threads = 4;
    pthread_t threads[num_threads];
    thread_args args[num_threads];

    int lines_per_thread = book.num_lines / num_threads;
    for (int i = 0; i < num_threads; i++) {
        args[i].book = &book;
        args[i].start_line = i * lines_per_thread;
        args[i].end_line = (i + 1) * lines_per_thread;

        pthread_create(&threads[i], NULL, thread_func, &args[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Free the allocated memory
    for (int i = 0; i < book.num_lines; i++) {
        free(book.lines[i]);
    }

    return EXIT_SUCCESS;
}