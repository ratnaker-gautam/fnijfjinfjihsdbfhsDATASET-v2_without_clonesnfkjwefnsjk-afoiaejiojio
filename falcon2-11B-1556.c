//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    char name[20];
    int age;
} Record;

int num_records;
int num_threads = 2;
Record records[10];

void *reader(void *arg) {
    pthread_t tid = pthread_self();
    int i;
    printf("Thread %d started\n", tid);
    for(i = 0; i < num_records; i++) {
        printf("Record %d: id=%d, name=%s, age=%d\n", i, records[i].id, records[i].name, records[i].age);
        pthread_mutex_lock(&lock);
        pthread_mutex_unlock(&lock);
    }
    printf("Thread %d ended\n", tid);
    return NULL;
}

void *writer(void *arg) {
    pthread_t tid = pthread_self();
    int i;
    printf("Thread %d started\n", tid);
    for(i = 0; i < num_records; i++) {
        printf("Writing record %d: id=%d, name=%s, age=%d\n", i, records[i].id, records[i].name, records[i].age);
        pthread_mutex_lock(&lock);
        records[i].id++;
        pthread_mutex_unlock(&lock);
    }
    printf("Thread %d ended\n", tid);
    return NULL;
}

int main(void) {
    int i;
    printf("Creating records\n");
    for(i = 0; i < num_records; i++) {
        records[i].id = i;
        strcpy(records[i].name, "John");
        records[i].age = 30;
    }
    printf("Creating database\n");
    pthread_t tid1, tid2;
    pthread_create(&tid1, NULL, reader, NULL);
    pthread_create(&tid2, NULL, writer, NULL);
    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);
    printf("Database created\n");
    return 0;
}