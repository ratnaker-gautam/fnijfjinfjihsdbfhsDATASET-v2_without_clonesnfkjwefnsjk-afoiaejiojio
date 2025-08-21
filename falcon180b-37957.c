//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACY_LENGTH 1000

struct conspiracy_theory {
    char *name;
    char *description;
};

void generate_conspiracy_theory(struct conspiracy_theory *theory) {
    const char *nouns[] = {
        "government",
        "aliens",
        "illuminati",
        "big pharma",
        "reptilians",
        "deep state",
        "freemasons",
        "new world order",
        "secret society",
        "shadow government"
    };

    const char *verbs[] = {
        "controls",
        "manipulates",
        "suppresses",
        "hides",
        "conspires",
        "plots",
        "schemes",
        "engineers",
        "orchestrates",
        "manufactures"
    };

    const char *adjectives[] = {
        "sinister",
        "nefarious",
        "malevolent",
        "devious",
        "cunning",
        "crafty",
        "diabolical",
        "Machiavellian",
        "ruthless",
        "vicious"
    };

    srand(time(NULL));
    int noun_index = rand() % sizeof(nouns) / sizeof(nouns[0]);
    int verb_index = rand() % sizeof(verbs) / sizeof(verbs[0]);
    int adjective_index = rand() % sizeof(adjectives) / sizeof(adjectives[0]);

    theory->name = malloc(MAX_CONSPIRACY_LENGTH);
    theory->description = malloc(MAX_CONSPIRACY_LENGTH);

    snprintf(theory->name, MAX_CONSPIRACY_LENGTH, "%s %s %s",
        (char *)adjectives[adjective_index],
        (char *)nouns[noun_index],
        (char *)verbs[verb_index]);

    snprintf(theory->description, MAX_CONSPIRACY_LENGTH,
        "The %s is a shadowy group of %s who are secretly %sing the world for their own nefarious purposes. They control governments, manipulate economies, and suppress the truth to maintain their grip on power. Beware the %s, for they are watching your every move.",
        theory->name,
        (char *)nouns[noun_index],
        (char *)verbs[verb_index],
        theory->name);
}

int main(void) {
    struct conspiracy_theory theory;
    generate_conspiracy_theory(&theory);

    printf("Conspiracy Theory: %s\n", theory.name);
    printf("Description: %s\n", theory.description);

    free(theory.name);
    free(theory.description);

    return 0;
}