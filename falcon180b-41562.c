//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CONSPIRACIES 50
#define MAX_WORDS_PER_CONSPIRACY 10
#define MAX_WORD_LENGTH 15

typedef struct {
    char words[MAX_WORDS_PER_CONSPIRACY][MAX_WORD_LENGTH];
    int num_words;
} Conspiracy;

void generate_conspiracy(Conspiracy* c) {
    c->num_words = rand() % (MAX_WORDS_PER_CONSPIRACY + 1);
    for (int i = 0; i < c->num_words; i++) {
        int word_length = rand() % (MAX_WORD_LENGTH + 1);
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < word_length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[word_length] = '\0';
        strcpy(c->words[i], word);
    }
}

void print_conspiracy(const Conspiracy* c) {
    printf("The ");
    for (int i = 0; i < c->num_words; i++) {
        printf("%s ", c->words[i]);
    }
    printf("conspiracy is afoot!\n");
}

int main() {
    srand(time(NULL));

    Conspiracy conspiracies[NUM_CONSPIRACIES];

    for (int i = 0; i < NUM_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
    }

    int user_choice;
    do {
        printf("Enter a number between 1 and %d to generate a conspiracy theory:\n", NUM_CONSPIRACIES - 1);
        scanf("%d", &user_choice);
        if (user_choice >= 1 && user_choice <= NUM_CONSPIRACIES - 1) {
            print_conspiracy(&conspiracies[user_choice]);
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    } while (1);

    return 0;
}