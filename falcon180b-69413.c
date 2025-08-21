//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 20

typedef struct {
    char word[MAX_SENTENCE_LENGTH];
    int length;
} Word;

void generateRandomConspiracyTheory(char* theory, int length) {
    srand(time(NULL));

    Word words[MAX_WORDS];
    int numWords = 0;

    char* nouns[] = {"government", "aliens", "illuminati", "secret society", "big pharma", "military", "corporations", "elites", "deep state", "new world order", "shadow government", "freemasons", "reptilians"};
    char* verbs[] = {"control", "manipulate", "hide", "conspire", "cover up", "influence", "suppress", "dominate", "enslave", "brainwash", "orchestrate", "engineer", "fabricate"};
    char* adjectives[] = {"sinister", "malevolent", "nefarious", "devious", "cunning", "evil", "corrupt", "treacherous", "shadowy", "clandestine", "covert", "underhanded", "unscrupulous"};

    for (int i = 0; i < MAX_WORDS; i++) {
        int index = rand() % 3;
        if (index == 0) {
            strcpy(words[i].word, adjectives[rand() % sizeof(adjectives) / sizeof(char*)]);
            words[i].length = strlen(words[i].word);
        } else if (index == 1) {
            strcpy(words[i].word, nouns[rand() % sizeof(nouns) / sizeof(char*)]);
            words[i].length = strlen(words[i].word);
        } else {
            strcpy(words[i].word, verbs[rand() % sizeof(verbs) / sizeof(char*)]);
            words[i].length = strlen(words[i].word);
        }
        numWords++;
    }

    strcpy(theory, "");
    for (int i = 0; i < length; i++) {
        int index = rand() % numWords;
        strcat(theory, words[index].word);
        strcat(theory, " ");
    }
}

int main() {
    char theory[MAX_SENTENCE_LENGTH * 10];
    int length = rand() % MAX_SENTENCE_LENGTH + 5;

    generateRandomConspiracyTheory(theory, length);

    printf("Random Conspiracy Theory: %s\n", theory);

    return 0;
}