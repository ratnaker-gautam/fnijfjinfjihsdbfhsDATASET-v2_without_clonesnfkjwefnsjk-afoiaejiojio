//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct conspiracy {
    char name[MAX_WORD_LENGTH];
    char details[MAX_WORD_LENGTH * 10];
};

void generate_conspiracy(struct conspiracy *conspiracy) {
    srand(time(NULL));

    int num_words = rand() % (MAX_WORDS - 3) + 3;
    char words[num_words][MAX_WORD_LENGTH];

    for (int i = 0; i < num_words; i++) {
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        char word[word_length + 1];
        for (int j = 0; j < word_length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[word_length] = '\0';
        strcpy(words[i], word);
    }

    strcpy(conspiracy->name, words[0]);
    int details_length = rand() % (MAX_WORD_LENGTH * 10) + 1;
    conspiracy->details[0] = '\0';

    for (int i = 0; i < details_length; i++) {
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        char word[word_length + 1];
        for (int j = 0; j < word_length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[word_length] = '\0';
        strcat(conspiracy->details, word);
        strcat(conspiracy->details, " ");
    }
}

int main() {
    struct conspiracy conspiracies[MAX_CONSPIRACIES];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
    }

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("Conspiracy #%d: %s\nDetails: %s\n\n", i + 1, conspiracies[i].name, conspiracies[i].details);
    }

    return 0;
}