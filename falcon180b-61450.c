//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 1000
#define MAX_CONSPIRACY_TERMS 20
#define MAX_CONSPIRACY_ACTORS 50

// Function prototypes
void generate_conspiracy(char* conspiracy);
void add_term(char* conspiracy, char* term);
void add_actor(char* conspiracy, char* actor);

int main() {
    srand(time(NULL));

    char conspiracy[MAX_CONSPIRACY_LENGTH];
    generate_conspiracy(conspiracy);

    printf("The conspiracy theory is: %s\n", conspiracy);

    return 0;
}

void generate_conspiracy(char* conspiracy) {
    int num_terms = rand() % MAX_CONSPIRACY_TERMS + 1;
    int num_actors = rand() % MAX_CONSPIRACY_ACTORS + 1;

    char terms[MAX_CONSPIRACY_TERMS][MAX_CONSPIRACY_LENGTH];
    char actors[MAX_CONSPIRACY_ACTORS][MAX_CONSPIRACY_LENGTH];

    for (int i = 0; i < num_terms; i++) {
        sprintf(terms[i], "%s %s", "secret", "society");
        add_term(conspiracy, terms[i]);
    }

    for (int i = 0; i < num_actors; i++) {
        sprintf(actors[i], "%s %s", "illuminati", "member");
        add_actor(conspiracy, actors[i]);
    }
}

void add_term(char* conspiracy, char* term) {
    int conspiracy_length = strlen(conspiracy);
    int term_length = strlen(term);

    if (conspiracy_length + term_length + 2 > MAX_CONSPIRACY_LENGTH) {
        return;
    }

    strcat(conspiracy, " ");
    strcat(conspiracy, term);
}

void add_actor(char* conspiracy, char* actor) {
    int conspiracy_length = strlen(conspiracy);
    int actor_length = strlen(actor);

    if (conspiracy_length + actor_length + 2 > MAX_CONSPIRACY_LENGTH) {
        return;
    }

    strcat(conspiracy, " ");
    strcat(conspiracy, actor);
}