//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    char *name;
    int age;
} person_t;

person_t *people = NULL;
int num_people = 0;

void *thread_func(void *arg) {
    int i;
    int start = *(int *) arg;
    int end = start + (num_people / MAX_THREADS);

    for (i = start; i < end; i++) {
        person_t *p = &people[i];
        printf("Thread %d processing person %s (%d years old)\n", pthread_self(), p->name, p->age);
        sleep(1);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        person_t *p = (person_t *) malloc(sizeof(person_t));
        p->id = i;
        p->name = (char *) malloc(10 * sizeof(char));
        sprintf(p->name, "Person %d", i);
        p->age = rand() % 100;

        people = (person_t *) realloc(people, sizeof(person_t) * (num_people + 1));
        people[num_people] = *p;
        num_people++;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        int start = i * num_people / MAX_THREADS;
        int end = (i == MAX_THREADS - 1)? num_people : (i + 1) * num_people / MAX_THREADS;

        pthread_create(&threads[i], NULL, thread_func, (void *) &start);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < num_people; i++) {
        person_t *p = &people[i];
        free(p->name);
        free(p);
    }

    free(people);

    return 0;
}