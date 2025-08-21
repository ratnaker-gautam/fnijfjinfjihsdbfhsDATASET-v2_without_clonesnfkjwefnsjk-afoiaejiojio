//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_QUESTIONS 10
#define NUM_THREADS 5

typedef struct {
    int id;
    int score;
} Student;

Student students[NUM_THREADS];

void *exam(void *arg) {
    int i;
    int *score = (int *) arg;

    for (i = 0; i < NUM_QUESTIONS; i++) {
        // Simulate answering a question
        if ((i + 1) % 3 == 0) {
            *score += 3;
        } else if ((i + 1) % 2 == 0) {
            *score += 2;
        } else {
            *score += 1;
        }
    }

    pthread_exit(NULL);
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int scores[NUM_THREADS] = {0};

    for (i = 0; i < NUM_THREADS; i++) {
        students[i].id = i + 1;
        pthread_create(&threads[i], NULL, exam, &scores[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Student ID | Score\n");
    for (i = 0; i < NUM_THREADS; i++) {
        printf("%d | %d\n", students[i].id, scores[i]);
    }

    return 0;
}