//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_NAMES 100
#define MAX_VERBS 50
#define MAX_NOUNS 50
#define MAX_ADJECTIVES 50

char *names[MAX_NAMES];
char *verbs[MAX_VERBS];
char *nouns[MAX_NOUNS];
char *adjectives[MAX_ADJECTIVES];

void init_words() {
    int i;
    for (i = 0; i < MAX_NAMES; i++) {
        names[i] = (char*)malloc(20 * sizeof(char));
        sprintf(names[i], "Name %d", i + 1);
    }

    for (i = 0; i < MAX_VERBS; i++) {
        verbs[i] = (char*)malloc(20 * sizeof(char));
        sprintf(verbs[i], "Verb %d", i + 1);
    }

    for (i = 0; i < MAX_NOUNS; i++) {
        nouns[i] = (char*)malloc(20 * sizeof(char));
        sprintf(nouns[i], "Noun %d", i + 1);
    }

    for (i = 0; i < MAX_ADJECTIVES; i++) {
        adjectives[i] = (char*)malloc(20 * sizeof(char));
        sprintf(adjectives[i], "Adjective %d", i + 1);
    }
}

void generate_conspiracy() {
    int i;
    char conspiracy[MAX_CONSPIRACY_LENGTH];
    conspiracy[0] = '\0';

    srand(time(NULL));
    i = rand() % MAX_NAMES;
    strcat(conspiracy, names[i]);
    strcat(conspiracy, " ");

    i = rand() % MAX_VERBS;
    strcat(conspiracy, verbs[i]);
    strcat(conspiracy, " ");

    i = rand() % MAX_NOUNS;
    strcat(conspiracy, nouns[i]);
    strcat(conspiracy, " ");

    i = rand() % MAX_ADJECTIVES;
    strcat(conspiracy, adjectives[i]);
    strcat(conspiracy, " ");

    for (i = 0; i < 10; i++) {
        conspiracy[strlen(conspiracy) - 1] = '\0';
        printf("%s\n", conspiracy);
        strcat(conspiracy, " ");
        i = rand() % 4;
        switch (i) {
            case 0:
                strcat(conspiracy, names[rand() % MAX_NAMES]);
                break;
            case 1:
                strcat(conspiracy, verbs[rand() % MAX_VERBS]);
                break;
            case 2:
                strcat(conspiracy, nouns[rand() % MAX_NOUNS]);
                break;
            case 3:
                strcat(conspiracy, adjectives[rand() % MAX_ADJECTIVES]);
                break;
        }
    }
}

int main() {
    init_words();
    generate_conspiracy();

    return 0;
}