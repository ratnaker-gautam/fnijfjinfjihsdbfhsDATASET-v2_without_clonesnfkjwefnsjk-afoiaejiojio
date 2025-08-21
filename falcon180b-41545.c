//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 100

struct conspiracy_theory {
    char name[MAX_CONSPIRACY_LENGTH];
    char description[MAX_CONSPIRACY_LENGTH];
};

void generate_theory(struct conspiracy_theory *theory) {
    char *adjectives[] = {"sinister", "shadowy", "clandestine", "nefarious", "secretive", "covert", "mysterious", "enigmatic"};
    char *nouns[] = {"cabal", "consortium", "group", "organization", "society", "union"};
    char *verbs[] = {"controls", "manipulates", "dominates", "influences", "guides", "pulls the strings of"};

    srand(time(NULL));
    int index = rand() % (sizeof(adjectives) / sizeof(char *));
    strcpy(theory->name, adjectives[index]);

    index = rand() % (sizeof(nouns) / sizeof(char *));
    strcat(theory->name, " ");
    strcat(theory->name, nouns[index]);

    index = rand() % (sizeof(verbs) / sizeof(char *));
    strcat(theory->name, " ");
    strcat(theory->name, verbs[index]);

    strcat(theory->name, " the world.");

    strcpy(theory->description, "");
    index = rand() % (sizeof(adjectives) / sizeof(char *));
    strcat(theory->description, adjectives[index]);
    strcat(theory->description, " and ");

    index = rand() % (sizeof(adjectives) / sizeof(char *));
    strcat(theory->description, adjectives[index]);
    strcat(theory->description, ", they seek to ");

    index = rand() % (sizeof(verbs) / sizeof(char *));
    strcat(theory->description, verbs[index]);
    strcat(theory->description, " every aspect of society.");
}

int main() {
    struct conspiracy_theory theory;

    generate_theory(&theory);

    printf("The %s is a %s group that seeks to %s.\n", theory.name, theory.description);

    return 0;
}