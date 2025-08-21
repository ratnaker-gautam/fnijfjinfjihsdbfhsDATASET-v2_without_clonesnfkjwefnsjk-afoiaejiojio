//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void add_word(WordFrequency *words, int *total_words, const char *new_word) {
    for (int i = 0; i < *total_words; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*total_words].word, new_word);
    words[*total_words].count = 1;
    (*total_words)++;
}

void print_word_frequencies(WordFrequency *words, int total_words) {
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void count_words(char *input, WordFrequency *words, int *total_words) {
    char *token = strtok(input, " ,.-\n");
    while (token != NULL) {
        to_lowercase(token);
        add_word(words, total_words, token);
        token = strtok(NULL, " ,.-\n");
    }
}

int main() {
    WordFrequency player1_words[MAX_WORDS] = {{"", 0}};
    WordFrequency player2_words[MAX_WORDS] = {{"", 0}};
    char player1_input[1000];
    char player2_input[1000];
    int total_words_player1 = 0;
    int total_words_player2 = 0;

    printf("Welcome to the Multiplayer Word Frequency Counter!\n");
    printf("Player 1, please enter your text:\n");
    fgets(player1_input, sizeof(player1_input), stdin);
    
    printf("Player 2, please enter your text:\n");
    fgets(player2_input, sizeof(player2_input), stdin);

    count_words(player1_input, player1_words, &total_words_player1);
    count_words(player2_input, player2_words, &total_words_player2);

    printf("\nWord frequencies for Player 1:\n");
    print_word_frequencies(player1_words, total_words_player1);
    
    printf("\nWord frequencies for Player 2:\n");
    print_word_frequencies(player2_words, total_words_player2);

    printf("\nComparison of word frequencies:\n");
    printf("Player 1 unique words:\n");
    for (int i = 0; i < total_words_player1; i++) {
        int found = 0;
        for (int j = 0; j < total_words_player2; j++) {
            if (strcmp(player1_words[i].word, player2_words[j].word) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s: %d\n", player1_words[i].word, player1_words[i].count);
        }
    }

    printf("\nPlayer 2 unique words:\n");
    for (int i = 0; i < total_words_player2; i++) {
        int found = 0;
        for (int j = 0; j < total_words_player1; j++) {
            if (strcmp(player2_words[i].word, player1_words[j].word) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s: %d\n", player2_words[i].word, player2_words[i].count);
        }
    }

    printf("\nThank you for participating! Goodbye!\n");
    return 0;
}