//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_CONSPIRACIES 100
#define MAX_WORDS 50
#define MAX_WORD_LEN 20

typedef struct {
    char name[MAX_WORD_LEN];
    char description[MAX_WORD_LEN];
} conspiracy_t;

conspiracy_t conspiracies[MAX_CONSPIRACIES];

void *generate_conspiracy(void *arg) {
    int i;
    char *subjects[MAX_WORDS];
    int num_subjects = 0;

    srand(time(NULL) + pthread_self());

    for (i = 0; i < MAX_WORDS; i++) {
        char word[MAX_WORD_LEN];
        sprintf(word, "subject_%d", i);
        subjects[i] = word;
        num_subjects++;
    }

    for (i = 0; i < num_subjects; i++) {
        int index = rand() % MAX_WORDS;
        char *subject = subjects[index];
        sprintf(conspiracies[i].name, "The %s Conspiracy", subject);
        sprintf(conspiracies[i].description, "A secret plot involving %s", subject);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_conspiracy, NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("Conspiracy #%d:\nName: %s\nDescription: %s\n\n", i, conspiracies[i].name, conspiracies[i].description);
    }

    return 0;
}