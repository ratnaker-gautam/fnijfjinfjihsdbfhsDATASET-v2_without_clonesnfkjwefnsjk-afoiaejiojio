//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *text;
    int length;
} text_t;

typedef struct {
    char *word;
    int score;
} word_t;

static word_t dict[] = {
    { "amazing",  10 },
    { "great",     8 },
    { "good",      6 },
    { "bad",      -6 },
    { "terrible", -10 },
};

static int compare_words(const void *a, const void *b) {
    return strcmp(((word_t *)a)->word, ((word_t *)b)->word);
}

static int get_sentiment(text_t *text) {
    int score = 0;
    char *token = strtok(text->text, " ");
    while (token != NULL) {
        word_t *word = bsearch(&token, dict, sizeof(dict) / sizeof(word_t), sizeof(word_t), compare_words);
        if (word != NULL) {
            score += word->score;
        }
        token = strtok(NULL, " ");
    }
    return score;
}

static void print_sentiment(text_t *text) {
    int score = get_sentiment(text);
    if (score > 0) {
        printf("The text is positive.\n");
    } else if (score < 0) {
        printf("The text is negative.\n");
    } else {
        printf("The text is neutral.\n");
    }
}

int main() {
    char *text1 = "This is a great product!";
    text_t text = { .text = text1, .length = strlen(text1) };
    print_sentiment(&text);
    return 0;
}