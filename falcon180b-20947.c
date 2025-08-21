//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS_PER_CONSPIRACY 10

typedef struct {
    char *words[MAX_WORDS_PER_CONSPIRACY];
    int num_words;
} Conspiracy;

void generate_conspiracy(Conspiracy *conspiracy) {
    const char *nouns[] = {"government", "illuminati", "aliens", "corporations", "secret societies"};
    const char *verbs[] = {"controls", "manipulates", "suppresses", "monitors", "influences"};
    const char *adjectives[] = {"sinister", "malevolent", "nefarious", "shadowy", "clandestine"};

    srand(time(NULL));
    conspiracy->num_words = rand() % MAX_WORDS_PER_CONSPIRACY + 1;

    for (int i = 0; i < conspiracy->num_words; i++) {
        int word_type = rand() % 3;
        switch (word_type) {
            case 0:
                conspiracy->words[i] = adjectives[rand() % sizeof(adjectives) / sizeof(adjectives[0])];
                break;
            case 1:
                conspiracy->words[i] = nouns[rand() % sizeof(nouns) / sizeof(nouns[0])];
                break;
            case 2:
                conspiracy->words[i] = verbs[rand() % sizeof(verbs) / sizeof(verbs[0])];
                break;
        }
    }
}

void print_conspiracy(const Conspiracy *conspiracy) {
    for (int i = 0; i < conspiracy->num_words; i++) {
        printf("%s ", conspiracy->words[i]);
    }
    printf("\n");
}

int main() {
    Conspiracy conspiracies[MAX_CONSPIRACIES];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
    }

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        print_conspiracy(&conspiracies[i]);
    }

    return 0;
}