//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int frequency;
    int sentiment;
} WordFrequency;

void initialize_word_frequency(WordFrequency *word_frequency) {
    word_frequency->frequency = 0;
    word_frequency->sentiment = 0;
}

void add_word(char *word, int sentiment, WordFrequency *word_frequency) {
    if (strlen(word) > MAX_WORD_LENGTH) {
        printf("Error: Word '%s' is too long.\n", word);
        return;
    }
    if (word_frequency->frequency >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        return;
    }
    strcpy(word_frequency->word, word);
    word_frequency->frequency++;
    word_frequency->sentiment += sentiment;
}

void print_word_frequency(WordFrequency *word_frequency) {
    printf("Word\tFrequency\tSentiment\n");
    for (int i = 0; i < word_frequency->frequency; i++) {
        printf("%s\t%d\t%d\n", word_frequency->word, word_frequency->frequency, word_frequency->sentiment / word_frequency->frequency);
    }
}

int main() {
    char input[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency word_frequency;

    initialize_word_frequency(&word_frequency);

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                strcpy(word, token);
                add_word(word, 1, &word_frequency);
            } else if (isdigit(token[0])) {
                strcpy(word, token);
                add_word(word, 0, &word_frequency);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    print_word_frequency(&word_frequency);

    return 0;
}