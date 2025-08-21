//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 1000
#define MAX_CONSPIRACY_ACTORS 100
#define ACTOR_TYPES 5

typedef struct {
    char *name;
    char *description;
} Actor;

Actor actors[MAX_CONSPIRACY_ACTORS];

void init_actors() {
    int i;
    for (i = 0; i < MAX_CONSPIRACY_ACTORS; i++) {
        actors[i].name = malloc(20 * sizeof(char));
        actors[i].description = malloc(100 * sizeof(char));
        sprintf(actors[i].name, "Actor %d", i + 1);
        sprintf(actors[i].description, "A mysterious figure with unknown motives.");
    }
}

void generate_conspiracy_theory(int length) {
    int i, j;
    char theory[MAX_CONSPIRACY_LENGTH];
    theory[0] = '\0';

    for (i = 0; i < length; i++) {
        int type = rand() % ACTOR_TYPES;
        int actor_index = rand() % MAX_CONSPIRACY_ACTORS;

        Actor *actor = &actors[actor_index];
        char *verb = (type == 0)? "is working with" : (type == 1)? "is secretly controlled by" : (type == 2)? "has infiltrated" : (type == 3)? "is blackmailing" : "is romantically involved with";

        strcat(theory, actor->name);
        strcat(theory, " ");
        strcat(theory, verb);
        strcat(theory, " ");

        if (type == 0 || type == 1 || type == 3) {
            strcat(theory, actors[rand() % MAX_CONSPIRACY_ACTORS].name);
        } else {
            strcat(theory, "a shadowy organization known only as \"The Syndicate\"");
        }

        strcat(theory, ".");
    }

    printf("Theory: %s\n", theory);
}

int main() {
    srand(time(NULL));
    init_actors();

    int length = rand() % MAX_CONSPIRACY_LENGTH + 10;
    generate_conspiracy_theory(length);

    return 0;
}