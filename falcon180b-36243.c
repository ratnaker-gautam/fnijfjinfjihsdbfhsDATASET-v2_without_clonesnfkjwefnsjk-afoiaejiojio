//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_NAMES 100
#define MAX_VERBS 100
#define MAX_NOUNS 100
#define MAX_ADJECTIVES 100

typedef struct {
    char *name;
    char *verb;
    char *noun;
    char *adjective;
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACY_LENGTH];
char names[MAX_NAMES][20];
char verbs[MAX_VERBS][20];
char nouns[MAX_NOUNS][20];
char adjectives[MAX_ADJECTIVES][20];

void generate_conspiracies() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < MAX_CONSPIRACY_LENGTH; i++) {
        conspiracies[i].name = names[rand() % MAX_NAMES];
        conspiracies[i].verb = verbs[rand() % MAX_VERBS];
        conspiracies[i].noun = nouns[rand() % MAX_NOUNS];
        conspiracies[i].adjective = adjectives[rand() % MAX_ADJECTIVES];
    }
}

void print_conspiracies() {
    int i;
    for (i = 0; i < MAX_CONSPIRACY_LENGTH; i++) {
        printf("Conspiracy #%d: %s %s the %s %s.\n", i + 1, conspiracies[i].name, conspiracies[i].verb, conspiracies[i].noun, conspiracies[i].adjective);
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_NAMES; i++) {
        sprintf(names[i], "Dr. %s", "Evil");
    }
    for (i = 0; i < MAX_VERBS; i++) {
        sprintf(verbs[i], "%s", "controls");
    }
    for (i = 0; i < MAX_NOUNS; i++) {
        sprintf(nouns[i], "%s", "the world");
    }
    for (i = 0; i < MAX_ADJECTIVES; i++) {
        sprintf(adjectives[i], "%s", "sinister");
    }
    generate_conspiracies();
    print_conspiracies();
    return 0;
}