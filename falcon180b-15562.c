//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int total_sentences;
} Sentiment;

void init_sentiment(Sentiment* sentiment) {
    for (int i = 0; i < MAX_WORDS; i++) {
        sentiment->words[i].count = 0;
    }
    sentiment->total_sentences = 0;
}

void add_word(Sentiment* sentiment, const char* word) {
    int i = 0;
    while (i < MAX_WORDS && sentiment->words[i].count > 0) {
        i++;
    }
    if (i < MAX_WORDS) {
        strncpy(sentiment->words[i].word, word, MAX_WORD_LENGTH);
        sentiment->words[i].count = 1;
    } else {
        printf("Error: Maximum number of words reached.\n");
    }
}

void analyze_sentiment(const char* sentence, Sentiment* sentiment) {
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    bool first_word = true;
    for (int i = 0; i < strlen(sentence); i++) {
        if (isspace(sentence[i])) {
            if (!first_word) {
                add_word(sentiment, word);
                word_count = 0;
            }
            first_word = false;
        } else {
            if (word_count >= MAX_WORD_LENGTH - 1) {
                printf("Error: Word too long.\n");
                return;
            }
            word[word_count++] = tolower(sentence[i]);
        }
    }
    if (!first_word) {
        add_word(sentiment, word);
    }
    sentiment->total_sentences++;
}

void print_sentiment(const Sentiment* sentiment) {
    printf("Total sentences: %d\n", sentiment->total_sentences);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (sentiment->words[i].count > 0) {
            printf("%s: %d\n", sentiment->words[i].word, sentiment->words[i].count);
        }
    }
}

int main() {
    Sentiment sentiment;
    init_sentiment(&sentiment);
    char sentence[MAX_SENTENCES][MAX_SENTENCES];
    int num_sentences = 0;
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    while (fgets(sentence[num_sentences], MAX_SENTENCES, file)!= NULL) {
        analyze_sentiment(sentence[num_sentences], &sentiment);
        num_sentences++;
        if (num_sentences >= MAX_SENTENCES) {
            break;
        }
    }
    fclose(file);
    print_sentiment(&sentiment);
    return 0;
}