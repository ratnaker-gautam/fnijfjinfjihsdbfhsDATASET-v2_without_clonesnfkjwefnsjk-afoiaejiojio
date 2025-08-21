//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>

#define MAX_THREADS 10
#define MAX_PAGES 1000
#define PAGE_SIZE 4096

typedef struct {
    int id;
    int start_page;
    int end_page;
} thread_data_t;

int pages[MAX_PAGES];

sem_t mutex;
sem_t thread_sem[MAX_THREADS];

void initialize_pages() {
    for (int i = 0; i < MAX_PAGES; i++) {
        pages[i] = 0;
    }
}

void* thread_function(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    int start_page = data->start_page;
    int end_page = data->end_page;

    for (int i = start_page; i <= end_page; i++) {
        sem_wait(&thread_sem[data->id]);
        pages[i] = 1;
        sem_post(&thread_sem[data->id]);
    }

    return NULL;
}

int main() {
    int num_threads = 5;
    int pages_per_thread = MAX_PAGES / num_threads;
    int start_page = 0;
    int end_page = 0;

    sem_init(&mutex, 0, 1);
    for (int i = 0; i < num_threads; i++) {
        sem_init(&thread_sem[i], 0, 1);
    }

    thread_data_t data[num_threads];
    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start_page = start_page;
        data[i].end_page = end_page;
        start_page += pages_per_thread;
        end_page += pages_per_thread;
        if (end_page > MAX_PAGES) {
            end_page = MAX_PAGES;
        }
    }

    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_pages = 0;
    for (int i = 0; i < MAX_PAGES; i++) {
        if (pages[i]) {
            total_pages++;
        }
    }

    printf("Total pages read: %d\n", total_pages);

    return 0;
}