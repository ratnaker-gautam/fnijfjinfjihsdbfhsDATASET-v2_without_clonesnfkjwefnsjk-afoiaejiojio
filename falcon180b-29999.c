//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct conspiracy {
    char name[MAX_WORD_LENGTH];
    char description[MAX_WORD_LENGTH * 10]; // max 10 sentences of 20 words each
};

void generate_conspiracy(struct conspiracy* c) {
    char nouns[MAX_WORDS][MAX_WORD_LENGTH] = {"aliens", "government", "illuminati", "secret society", "big pharma", "deep state", "lizard people", "new world order", "freemasons", "Bilderberg Group"};
    char verbs[MAX_WORDS][MAX_WORD_LENGTH] = {"control", "manipulate", "cover up", "plot", "scheme", "conspire", "dominate", "enslave", "brainwash", "exploit"};
    char adjectives[MAX_WORDS][MAX_WORD_LENGTH] = {"sinister", "malevolent", "nefarious", "devious", "cunning", "diabolical", "evil", "corrupt", "treacherous", "shadowy"};

    srand(time(NULL));
    int num_sentences = rand() % 5 + 1; // between 1 and 5 sentences
    int noun_index = rand() % 10;
    int verb_index = rand() % 10;
    int adj_index = rand() % 10;

    strcpy(c->name, nouns[noun_index]);
    sprintf(c->description, "%s %s %s conspiracy involving %s.", adjectives[adj_index], verbs[verb_index], nouns[noun_index], nouns[noun_index]);

    for (int i = 1; i < num_sentences; i++) {
        noun_index = rand() % 10;
        verb_index = rand() % 10;
        adj_index = rand() % 10;

        strcat(c->description, " ");
        strcat(c->description, adjectives[adj_index]);
        strcat(c->description, " ");
        strcat(c->description, verbs[verb_index]);
        strcat(c->description, " ");
        strcat(c->description, nouns[noun_index]);
        strcat(c->description, ".");
    }
}

int main() {
    struct conspiracy conspiracies[MAX_CONSPIRACIES];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
        printf("%s\n", conspiracies[i].description);
    }

    return 0;
}