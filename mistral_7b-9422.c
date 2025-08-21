//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define WORD_LEN 50

struct word_t {
    char word[WORD_LEN];
    int sentiment;
};

struct word_t words[MAX_WORDS];
int num_words = 0;

void init_words() {
    words[num_words++].sentiment = 1;
    strcpy(words[num_words-1].word, "happy");

    words[num_words++].sentiment = 2;
    strcpy(words[num_words-1].word, "joyful");

    words[num_words++].sentiment = 3;
    strcpy(words[num_words-1].word, "excited");

    words[num_words++].sentiment = 4;
    strcpy(words[num_words-1].word, "elated");

    words[num_words++].sentiment = 5;
    strcpy(words[num_words-1].word, "blissful");

    words[num_words++].sentiment = -1;
    strcpy(words[num_words-1].word, "sad");

    words[num_words++].sentiment = -2;
    strcpy(words[num_words-1].word, "depressed");

    words[num_words++].sentiment = -3;
    strcpy(words[num_words-1].word, "miserable");

    words[num_words++].sentiment = -4;
    strcpy(words[num_words-1].word, "disappointed");

    words[num_words++].sentiment = -5;
    strcpy(words[num_words-1].word, "despondent");

    words[num_words++].sentiment = 0;
    strcpy(words[num_words-1].word, "neutral");
}

bool is_alphanumeric(char c) {
    return (isalpha(c) || isdigit(c) || c == '_');
}

void process_sentence(char *sentence) {
    int length = strlen(sentence);
    int i = 0;
    int sentiment_sum = 0;
    char word[WORD_LEN];

    for (; i < length && i < WORD_LEN; i++) {
        if (is_alphanumeric(sentence[i])) {
            word[i] = tolower(sentence[i]);
            word[i+1] = '\0';
            int j;

            for (j = 0; j < num_words; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    sentiment_sum += words[j].sentiment;
                    break;
                }
            }

            if (j == num_words) {
                words[num_words++].sentiment = 0;
                strcpy(words[num_words-1].word, word);
                sentiment_sum += words[num_words-1].sentiment;
            }
        }
    }

    printf("Sentiment score for sentence: %s = %d\n", sentence, sentiment_sum);
}

int main() {
    init_words();
    char input[100];

    while (true) {
        printf("Enter a sentence or type 'quit' to exit: ");
        scanf("%s", input);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        process_sentence(input);
    }

    return 0;
}