//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_THEORIES 100

typedef struct {
    char* name;
    char* description;
} Theory;

Theory theories[MAX_THEORIES];
int num_theories = 0;

void generate_theory() {
    int rand1 = rand() % 10;
    int rand2 = rand() % 10;
    int rand3 = rand() % 10;
    int rand4 = rand() % 10;

    char* nouns[] = {"government", "corporations", "aliens", "secret society", "illuminati", "lizard people", "time travelers", "reptilians", "zombies", "robots"};
    char* verbs[] = {"control", "manipulate", "enslave", "monitor", "experiment on", "brainwash", "infiltrate", "dominate", "eradicate", "replace"};
    char* adjectives[] = {"sinister", "nefarious", "evil", "malevolent", "shadowy", "clandestine", "covert", "hidden", "underground", "occult"};

    char* theory_name = malloc(100 * sizeof(char));
    sprintf(theory_name, "%s %s %s %s", adjectives[rand() % 10], nouns[rand1], verbs[rand2], nouns[rand3]);
    theories[num_theories].name = theory_name;

    char* theory_description = malloc(1000 * sizeof(char));
    sprintf(theory_description, "It is widely believed that %s are secretly %sing %s for their own %s purposes. Despite numerous attempts to expose the truth, the %s continue to operate in the shadows, pulling the strings of society like puppeteers.",
        nouns[rand1], verbs[rand2], nouns[rand3], adjectives[rand4], nouns[rand1]);
    theories[num_theories].description = theory_description;

    num_theories++;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory();
    }

    printf("Random Conspiracy Theories:\n");
    for (int i = 0; i < num_theories; i++) {
        printf("%s\n%s\n", theories[i].name, theories[i].description);
    }

    return 0;
}