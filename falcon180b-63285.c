//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_CONSPIRACY_LENGTH 50

typedef struct {
    char conspiracy[MAX_CONSPIRACY_LENGTH];
    int length;
} Conspiracy;

void *generate_conspiracy(void *arg) {
    Conspiracy *conspiracy = (Conspiracy *) arg;
    char *nouns[] = {"aliens", "government", "illuminati", "reptilians", "Bigfoot"};
    char *verbs[] = {"controls", "manipulates", "suppresses", "monitors", "influences"};
    char *adjectives[] = {"secret", "hidden", "mysterious", "covert", "classified"};

    srand(time(NULL) + pthread_self());
    int num_nouns = rand() % 5 + 1;
    int num_verbs = rand() % 5 + 1;
    int num_adjectives = rand() % 5 + 1;

    int i;
    for (i = 0; i < num_nouns; i++) {
        strcat(conspiracy->conspiracy, nouns[rand() % 5]);
        strcat(conspiracy->conspiracy, " ");
    }

    for (i = 0; i < num_verbs; i++) {
        strcat(conspiracy->conspiracy, verbs[rand() % 5]);
        strcat(conspiracy->conspiracy, " ");
    }

    for (i = 0; i < num_adjectives; i++) {
        strcat(conspiracy->conspiracy, adjectives[rand() % 5]);
        strcat(conspiracy->conspiracy, " ");
    }

    conspiracy->length = strlen(conspiracy->conspiracy);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    Conspiracy conspiracies[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        conspiracies[i].length = 0;
        pthread_create(&threads[i], NULL, generate_conspiracy, &conspiracies[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Conspiracies:\n");
    for (i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d: %s\n", i, conspiracies[i].conspiracy);
    }

    return 0;
}