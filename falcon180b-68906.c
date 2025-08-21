//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 100

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
} Conspiracy;

void generate_conspiracy(Conspiracy *conspiracy) {
    conspiracy->num_words = rand() % (MAX_WORDS - 2) + 2;
    for (int i = 0; i < conspiracy->num_words; i++) {
        conspiracy->words[i] = malloc(10 * sizeof(char));
        sprintf(conspiracy->words[i], "word%d", i);
    }
}

void print_conspiracy(Conspiracy *conspiracy) {
    printf("Conspiracy: ");
    for (int i = 0; i < conspiracy->num_words; i++) {
        printf("%s ", conspiracy->words[i]);
    }
    printf("\n");
}

void free_conspiracy(Conspiracy *conspiracy) {
    for (int i = 0; i < conspiracy->num_words; i++) {
        free(conspiracy->words[i]);
    }
}

void *generate_conspiracies(void *arg) {
    int id = *(int *) arg;
    srand(time(NULL) + id);

    Conspiracy conspiracies[MAX_CONSPIRACIES];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
        print_conspiracy(&conspiracies[i]);
        free_conspiracy(&conspiracies[i]);
    }

    return NULL;
}

int main() {
    pthread_t threads[10];

    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, generate_conspiracies, (void *) &i);
    }

    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}