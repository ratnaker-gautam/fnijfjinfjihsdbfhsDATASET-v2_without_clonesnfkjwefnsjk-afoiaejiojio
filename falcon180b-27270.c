//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 100
#define MAX_WORDS 1000

struct theory {
    char name[MAX_WORDS];
    char description[MAX_WORDS];
};

void generate_theory(struct theory *theory) {
    int i, j;
    char *nouns[10] = {"government", "aliens", "illuminati", "corporations", "secret societies", "elites", "deep state", "big pharma", "media", "technology"};
    char *verbs[10] = {"control", "manipulate", "enslave", "oppress", "deceive", "brainwash", "censor", "poison", "monitor", "experiment"};
    char *adjectives[10] = {"sinister", "malevolent", "nefarious", "shadowy", "covert", "clandestine", "hidden", "secret", "unseen", "occult"};

    srand(time(NULL));
    theory->name[0] = '\0';
    theory->description[0] = '\0';

    for (i = 0; i < 3; i++) {
        j = rand() % 10;
        strcat(theory->name, nouns[j]);
        strcat(theory->name, " ");
    }

    for (i = 0; i < 3; i++) {
        j = rand() % 10;
        strcat(theory->description, verbs[j]);
        strcat(theory->description, " ");
    }

    for (i = 0; i < 3; i++) {
        j = rand() % 10;
        strcat(theory->description, adjectives[j]);
        strcat(theory->description, " ");
    }

    strcat(theory->description, "conspiracy to ");
    strcat(theory->description, theory->name);
}

int main() {
    int i;
    struct theory theories[MAX_THEORIES];

    for (i = 0; i < MAX_THEORIES; i++) {
        generate_theory(&theories[i]);
        printf("Theory %d: %s\n", i+1, theories[i].name);
        printf("Description: %s\n\n", theories[i].description);
    }

    return 0;
}