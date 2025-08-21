//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 5

typedef struct {
    char name[20];
    int age;
} Record;

Record records[NUM_THREADS];

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void insert_record(int thread_id) {
    printf("Inserting record for thread %d\n", thread_id);
    pthread_mutex_lock(&lock);
    records[thread_id].name[0] = 'A';
    records[thread_id].name[1] = 'P';
    records[thread_id].name[2] = 'P';
    records[thread_id].name[3] = 'L';
    records[thread_id].name[4] = 'Y';
    records[thread_id].name[5] = '\0';
    records[thread_id].age = 25;
    pthread_mutex_unlock(&lock);
}

void delete_record(int thread_id) {
    printf("Deleting record for thread %d\n", thread_id);
    pthread_mutex_lock(&lock);
    for (int i = 0; i < NUM_THREADS; i++) {
        if (records[i].name[0] == 'A' && records[i].name[1] == 'P' &&
            records[i].name[2] == 'P' && records[i].name[3] == 'L' &&
            records[i].name[4] == 'Y' && records[i].name[5] == '\0' &&
            records[i].age == 25) {
            records[i].name[0] = 'X';
            records[i].name[1] = 'X';
            records[i].name[2] = 'X';
            records[i].name[3] = 'X';
            records[i].name[4] = 'X';
            records[i].name[5] = '\0';
            records[i].age = 0;
        }
    }
    pthread_mutex_unlock(&lock);
}

void print_records() {
    printf("Records: \n");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("%s, %d\n", records[i].name, records[i].age);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, insert_record, (void*)i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_records();

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, delete_record, (void*)i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_records();

    return 0;
}