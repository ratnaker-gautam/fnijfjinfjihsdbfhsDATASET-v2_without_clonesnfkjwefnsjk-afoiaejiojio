//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_LENGTH 50
#define NUM_WORDS 1000
#define ALPHABET_SIZE 26

typedef struct {
    char word[WORD_LENGTH];
    int sentiment;
} Word;

void generate_dream_words(Word words[]) {
    int i;
    char dream_letters[ALPHABET_SIZE][WORD_LENGTH];

    for (i = 0; i < ALPHABET_SIZE; i++) {
        int j;
        char letter = 'A' + i;
        for (j = 0; j < WORD_LENGTH; j++) {
            dream_letters[i][j] = letter;
            if (j > 0 && rand() % 2) dream_letters[i][j] = toupper(letter);
            if (j > 10 && rand() % 3) dream_letters[i][j] = '_';
        }
        strcpy(words[i + NUM_WORDS].word, dream_letters[i]);
        words[i + NUM_WORDS].sentiment = rand() % 3 - 1;
    }
}

int main() {
    Word input_words[NUM_WORDS];
    Word dream_words[NUM_WORDS];
    int num_input_words, i, j;

    srand(time(NULL));

    generate_dream_words(dream_words);

    printf("Enter the number of input words: ");
    scanf("%d", &num_input_words);

    for (i = 0; i < num_input_words; i++) {
        printf("Enter word %d: ", i + 1);
        scanf("%s", input_words[i].word);
        strcpy(input_words[i].word, input_words[i].word);
        for (j = 0; j < strlen(input_words[i].word); j++) {
            if (isalpha(input_words[i].word[j])) {
                input_words[i].word[j] = toupper(input_words[i].word[j]);
            }
        }
    }

    printf("\nDream words:\n");
    for (i = NUM_WORDS; i < NUM_WORDS + ALPHABET_SIZE; i++) {
        printf("%s ", dream_words[i].word);
        printf("(Sentiment: %s)\n", (dream_words[i].sentiment >= 0) ? "Positive" : (dream_words[i].sentiment <= -1) ? "Negative" : "Neutral");
    }

    printf("\nInput words:\n");
    for (i = 0; i < num_input_words; i++) {
        int sentiment = 0;
        for (j = 0; j < strlen(input_words[i].word); j++) {
            if (isalpha(input_words[i].word[j])) {
                int index = input_words[i].word[j] - 'A';
                sentiment += dream_words[index + NUM_WORDS].sentiment;
            }
        }
        printf("%s ", input_words[i].word);
        printf("(Sentiment: %s)\n", (sentiment >= 0) ? "Positive" : (sentiment <= -1) ? "Negative" : "Neutral");
    }

    return 0;
}