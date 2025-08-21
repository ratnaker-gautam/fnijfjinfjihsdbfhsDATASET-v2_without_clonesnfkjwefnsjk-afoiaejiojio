//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_THREADS 4
#define NUM_RECORDS 10

typedef struct {
    char name[50];
    int age;
    char job[50];
} Record;

Record records[NUM_RECORDS];

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void* thread_function(void* arg) {
    int thread_id = (int)arg;
    Record* record = &records[thread_id];
    for (int i = 0; i < NUM_RECORDS; i++) {
        if (strcmp(record->name, records[i].name) == 0) {
            pthread_mutex_lock(&lock);
            record->age++;
            pthread_mutex_unlock(&lock);
            break;
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        Record record;
        sprintf(record.name, "Record %d", i);
        record.age = 0;
        record.job[0] = '\0';
        strcpy(records[i].name, record.name);
        records[i].age = record.age;
        strcpy(records[i].job, record.job);
        pthread_create(&threads[i], NULL, thread_function, (void*)i);
    }
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    for (i = 0; i < NUM_RECORDS; i++) {
        printf("%s (%d) %s\n", records[i].name, records[i].age, records[i].job);
    }
    return 0;
}