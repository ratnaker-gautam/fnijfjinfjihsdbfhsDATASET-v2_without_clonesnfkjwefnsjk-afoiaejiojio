//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int sentiment;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

int is_positive(char *word) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcasecmp(words[i].word, word) == 0) {
            return words[i].sentiment;
        }
    }

    // Default sentiment for unknown words is neutral
    return 0;
}

void add_word(char *word, int sentiment) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }

    strcpy(words[num_words].word, word);
    words[num_words].sentiment = sentiment;
    num_words++;
}

int main() {
    char input[1000];
    int sum_sentiment = 0;
    int num_words_in_sentence = 0;

    // Add some words with known sentiment
    add_word("amazing", 3);
    add_word("awesome", 3);
    add_word("terrific", 3);
    add_word("marvelous", 3);
    add_word("great", 2);
    add_word("good", 1);
    add_word("bad", -1);
    add_word("terrible", -3);
    add_word("hate", -2);

    printf("Enter a sentence: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    char *token = strtok(input, " ");
    while (token != NULL) {
        int sentiment = is_positive(token);
        sum_sentiment += sentiment;
        num_words_in_sentence++;
        token = strtok(NULL, " ");
    }

    printf("Sentiment score for the sentence: %d\n", sum_sentiment);
    printf("Average sentiment per word: %d\n", sum_sentiment / num_words_in_sentence);

    return 0;
}