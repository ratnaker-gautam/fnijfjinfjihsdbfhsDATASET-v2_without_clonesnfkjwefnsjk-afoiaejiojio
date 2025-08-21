//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 10

typedef struct {
    int id;
    char name[20];
    int age;
    int score;
} Person;

void *runner(void *pArg) {
    Person *person = (Person *)pArg;
    int i;
    for (i = 0; i < person->age; i++) {
        person->score += i;
    }
    pthread_exit(0);
}

int main() {
    int i, j, numThreads;
    pthread_t threads[MAX_THREADS];
    Person people[MAX_SIZE];

    printf("Enter number of threads: ");
    scanf("%d", &numThreads);

    printf("Enter name, age and score for each person:\n");
    for (i = 0; i < numThreads; i++) {
        scanf("%s %d %d", people[i].name, &people[i].age, &people[i].score);
    }

    for (i = 0; i < numThreads; i++) {
        pthread_create(&threads[i], NULL, runner, (void *)&people[i]);
    }

    for (i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Results:\n");
    for (i = 0; i < numThreads; i++) {
        printf("%s: %d\n", people[i].name, people[i].score);
    }

    return 0;
}