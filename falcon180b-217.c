//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 50
#define MAX_CONSPIRACY_WORDS 20
#define MAX_CONSPIRACY_THEMES 10

typedef struct {
    char *name;
    char *description;
} conspiracy_theme_t;

typedef struct {
    char *word;
    int probability;
} conspiracy_word_t;

typedef struct {
    char *words[MAX_CONSPIRACY_WORDS];
    int num_words;
    conspiracy_theme_t *theme;
} conspiracy_t;

void init_conspiracy_theme(conspiracy_theme_t *theme, char *name, char *description) {
    theme->name = name;
    theme->description = description;
}

void init_conspiracy_word(conspiracy_word_t *word, char *str, int probability) {
    word->word = str;
    word->probability = probability;
}

void init_conspiracy(conspiracy_t *conspiracy, conspiracy_theme_t *theme, conspiracy_word_t words[], int num_words) {
    conspiracy->theme = theme;
    conspiracy->num_words = num_words;
    for (int i = 0; i < num_words; i++) {
        conspiracy->words[i] = words[i].word;
    }
}

void generate_conspiracy(conspiracy_t *conspiracy) {
    srand(time(NULL));
    for (int i = 0; i < conspiracy->num_words; i++) {
        int random_index = rand() % conspiracy->num_words;
        char *random_word = conspiracy->words[random_index];
        printf("%s ", random_word);
    }
    printf("\n");
}

int main() {
    conspiracy_theme_t theme1;
    init_conspiracy_theme(&theme1, "Government", "The government is hiding the truth from us.");

    conspiracy_word_t words1[] = {
        { "cover-up", 50 },
        { "classified", 40 },
        { "secret", 30 },
        { "hidden", 20 },
        { "manipulation", 10 }
    };

    conspiracy_t conspiracy1;
    init_conspiracy(&conspiracy1, &theme1, words1, sizeof(words1) / sizeof(words1[0]));

    for (int i = 0; i < 10; i++) {
        generate_conspiracy(&conspiracy1);
    }

    return 0;
}