//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 10
#define MAX_CONSPIRACY_LENGTH 50

typedef struct {
    char conspiracy[MAX_CONSPIRACY_LENGTH];
    int length;
} Conspiracy;

void generate_conspiracy(Conspiracy *conspiracy) {
    char nouns[10][20] = {"government", "illuminati", "aliens", "big pharma", "secret society", "deep state", "global elite", "corporate overlords", "new world order", "lizard people"};
    char verbs[10][20] = {"controls", "manipulates", "conspires", "plots", "schemes", "dominates", "rules", "regulates", "dictates", "influences"};
    char prepositions[10][20] = {"over", "behind the scenes of", "in cahoots with", "through", "under the guise of", "using", "via", "with the help of", "alongside", "in league with"};

    srand(time(NULL));
    int noun_index = rand() % 10;
    int verb_index = rand() % 10;
    int preposition_index = rand() % 10;

    strcpy(conspiracy->conspiracy, prepositions[preposition_index]);
    strcat(conspiracy->conspiracy, " ");
    strcat(conspiracy->conspiracy, nouns[noun_index]);
    strcat(conspiracy->conspiracy, " ");
    strcat(conspiracy->conspiracy, verbs[verb_index]);
    strcat(conspiracy->conspiracy, " ");
    strcat(conspiracy->conspiracy, "the world.");

    conspiracy->length = strlen(conspiracy->conspiracy);
}

void *thread_func(void *arg) {
    Conspiracy *conspiracy = arg;

    generate_conspiracy(conspiracy);

    printf("Thread %d generated conspiracy: %s\n", (int)pthread_self(), conspiracy->conspiracy);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    Conspiracy conspiracies[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        conspiracies[i].length = 0;
        pthread_create(&threads[i], NULL, thread_func, &conspiracies[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}