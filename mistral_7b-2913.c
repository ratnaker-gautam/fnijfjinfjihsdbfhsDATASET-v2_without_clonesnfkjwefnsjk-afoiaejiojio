//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int sentiment_score;
} Word;

bool is_vowel(char c) {
    switch (tolower(c)) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
            return true;
        default:
            return false;
    }
}

int count_vowels(const char *word) {
    int count = 0;
    const char *p = word;

    while (*p != '\0') {
        if (is_vowel(*p)) {
            count++;
        }
        p++;
    }

    return count;
}

void extract_words(const char *text, Word words[MAX_WORDS]) {
    int word_index = 0;
    char word[WORD_LENGTH];
    int length = 0;

    for (const char *p = text; *p != '\0'; ) {
        if (isspace(*p)) {
            word[length] = '\0';

            if (word_index < MAX_WORDS - 1) {
                strcpy(words[word_index++].word, word);
                words[word_index - 1].word[strlen(words[word_index - 1].word)] = '\0';
                length = 0;
            } else {
                break;
            }

            p++;
            continue;
        }

        word[length++] = *p;
        p++;
    }

    words[word_index - 1].word[strlen(words[word_index - 1].word)] = '\0';
}

int analyze_sentiment(const Word *words, int num_words) {
    int sentiment_score = 0;

    for (int i = 0; i < num_words; i++) {
        int vowel_count = count_vowels(words[i].word);
        int score = pow(2, vowel_count);
        sentiment_score += score;
    }

    return sentiment_score;
}

int main(void) {
    char text[100] = "I love C programming. It's amazing!";
    Word words[MAX_WORDS];
    int num_words;
    int sentiment_score;

    extract_words(text, words);
    num_words = sizeof(words) / sizeof(words[0]);
    sentiment_score = analyze_sentiment(words, num_words);

    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}