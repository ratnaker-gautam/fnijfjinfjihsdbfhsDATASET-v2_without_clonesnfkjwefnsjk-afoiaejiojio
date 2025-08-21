//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 20
#define NUM_SENTENCES 10

typedef struct sentence_t {
    char words[MAX_WORDS][MAX_SENTENCE_LENGTH];
    int num_words;
} sentence_t;

void generate_sentence(sentence_t* sentence) {
    char* nouns[] = {"planet", "spaceship", "alien", "star", "galaxy", "robot", "asteroid", "nebula", "wormhole", "black hole"};
    char* verbs[] = {"explore", "conquer", "discover", "fight", "escape", "destroy", "survive", "colonize", "trade", "communicate"};
    char* adjectives[] = {"dangerous", "mysterious", "exciting", "unknown", "futuristic", "advanced", "beautiful", "hostile", "peaceful", "inhabited"};

    int num_words = rand() % 5 + 1;
    for (int i = 0; i < num_words; i++) {
        int word_type = rand() % 3;
        if (word_type == 0) {
            strcpy(sentence->words[i], adjectives[rand() % 10]);
        } else if (word_type == 1) {
            strcpy(sentence->words[i], nouns[rand() % 10]);
        } else {
            strcpy(sentence->words[i], verbs[rand() % 10]);
        }
    }
    sentence->num_words = num_words;
}

void print_sentence(sentence_t* sentence) {
    for (int i = 0; i < sentence->num_words; i++) {
        printf("%s ", sentence->words[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    sentence_t sentences[NUM_SENTENCES];

    for (int i = 0; i < NUM_SENTENCES; i++) {
        generate_sentence(&sentences[i]);
    }

    for (int i = 0; i < NUM_SENTENCES; i++) {
        print_sentence(&sentences[i]);
    }

    return 0;
}