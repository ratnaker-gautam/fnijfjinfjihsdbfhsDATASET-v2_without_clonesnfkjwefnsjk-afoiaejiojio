//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10

typedef struct {
    char *english;
    char *alien;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void generate_words() {
    srand(time(NULL));

    for (int i = 0; i < MAX_WORDS; i++) {
        char english[MAX_WORD_LENGTH + 1] = "";
        char alien[MAX_WORD_LENGTH + 1] = "";

        for (int j = 0; j < rand() % 5 + 2; j++) {
            int c = rand() % 26 + 'a';
            english[j] = c;
            alien[j] = c;
        }

        english[rand() % 5 + 2] = '\0';
        alien[rand() % 5 + 2] = '\0';

        words[num_words++] = (word_t) {
           .english = strdup(english),
           .alien = strdup(alien)
        };
    }
}

int main() {
    generate_words();

    FILE *dict = fopen("dictionary.txt", "w");

    if (!dict) {
        fprintf(stderr, "Error: could not open dictionary.txt for writing.\n");
        return 1;
    }

    fprintf(dict, "English  Alien\n");

    for (int i = 0; i < num_words; i++) {
        fprintf(dict, "%s  %s\n", words[i].english, words[i].alien);
    }

    fclose(dict);

    return 0;
}