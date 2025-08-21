//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_WORDS 10000
#define HASH_TABLE_SIZE 10000

typedef struct {
    char word[50];
    int sentiment_score;
} Word;

Word words[NUM_WORDS];
int hash_table[HASH_TABLE_SIZE];

int hsh(char *str) {
    int hash = 0;
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        hash += tolower(str[i]) * (i + 1);
    }

    return abs(hash % HASH_TABLE_SIZE);
}

void add_word(char *word, int sentiment_score) {
    int index = hsh(word);

    if (hash_table[index] >= 0) {
        for (int i = index; i < HASH_TABLE_SIZE; i++) {
            if (hash_table[i] < 0) {
                strcpy(words[i].word, word);
                words[i].sentiment_score = sentiment_score;
                hash_table[i] = i;
                break;
            }
        }
    } else {
        for (int i = 0; i < HASH_TABLE_SIZE; i++) {
            if (hash_table[i] < 0) {
                strcpy(words[i].word, word);
                words[i].sentiment_score = sentiment_score;
                hash_table[i] = i;
                break;
            }
        }
    }
}

int get_sentiment_score(char *sentence) {
    char *tokens[MAX_SENTENCE_LENGTH];
    int num_tokens = 0;
    int total_score = 0;

    char *token = strtok(sentence, " ,.-:;()[]{}|\\\"\'");
    while (token != NULL) {
        int index = hsh(token);

        if (hash_table[index] >= 0) {
            total_score += words[hash_table[index]].sentiment_score;
            num_tokens++;
        }

        token = strtok(NULL, " ,.-:;()[]{}|\\\"\'");
    }

    total_score /= num_tokens;

    return total_score;
}

int main() {
    srand(time(NULL));

    add_word("happy", 1);
    add_word("sad", -1);
    add_word("good", 1);
    add_word("bad", -1);
    add_word("love", 2);
    add_word("hate", -2);

    char sentence[MAX_SENTENCE_LENGTH];
    int i;

    for (i = 0; i < 10; i++) {
        printf("Enter a sentence: ");
        scanf("%s", sentence);

        int sentiment_score = get_sentiment_score(sentence);

        printf("Sentiment score for '%s' is: %d\n", sentence, sentiment_score);
    }

    return 0;
}