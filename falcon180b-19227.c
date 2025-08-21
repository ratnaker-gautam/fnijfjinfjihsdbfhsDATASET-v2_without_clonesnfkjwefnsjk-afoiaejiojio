//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_THREADS 10

typedef struct {
    char name[MAX_SIZE];
    int id;
} Person;

Person *people = NULL;
int num_people = 0;

void *search_thread(void *arg) {
    char *query = arg;
    int i;

    for (i = 0; i < num_people; i++) {
        if (strcmp(people[i].name, query) == 0) {
            printf("Found person with ID %d\n", people[i].id);
            return NULL;
        }
    }

    printf("Person not found\n");
    return NULL;
}

int main() {
    int i;
    char input[MAX_SIZE];

    people = malloc(MAX_SIZE * sizeof(Person));

    printf("Enter people information (name ID):\n");
    while (scanf("%s %d", input, &people[num_people].id) == 2) {
        strcpy(people[num_people].name, input);
        num_people++;
    }

    printf("Enter search query:\n");
    scanf("%s", input);

    pthread_t threads[MAX_THREADS];
    int num_threads = 0;

    while (num_threads < MAX_THREADS && num_people > 0) {
        pthread_create(&threads[num_threads], NULL, search_thread, input);
        num_threads++;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(people);
    return 0;
}