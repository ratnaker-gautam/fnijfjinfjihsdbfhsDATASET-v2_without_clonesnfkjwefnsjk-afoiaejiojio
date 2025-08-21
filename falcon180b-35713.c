//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_QUESTIONS 10
#define NUM_THREADS 10
#define MAX_ANSWER_LENGTH 100

typedef struct {
    int id;
    char answer[MAX_ANSWER_LENGTH];
} student_t;

student_t students[NUM_THREADS];

void *exam(void *arg) {
    int i;
    char question[MAX_ANSWER_LENGTH];

    pthread_t thread_id = pthread_self();
    printf("Thread %d started\n", thread_id);

    for (i = 0; i < NUM_QUESTIONS; i++) {
        if (i == 3 || i == 7) {
            sprintf(question, "What is the capital of %s? ", "France");
        } else {
            sprintf(question, "What is %d + %d? ", i + 1, i + 2);
        }

        printf("Thread %d answering question %d: %s\n", thread_id, i + 1, question);
        fflush(stdout);
        sleep(1);

        strcpy(students[thread_id].answer, question);
    }

    printf("Thread %d finished\n", thread_id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;

    srand(time(NULL));
    for (i = 0; i < NUM_THREADS; i++) {
        students[i].id = i + 1;
        rc = pthread_create(&threads[i], NULL, exam, (void *)&students[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished.\n");
    return 0;
}