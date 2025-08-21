//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: innovative
// Embark on a linguistic expedition with this C Sentiment Analysis tool!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Lexicon for sentiment analysis
typedef struct {
    char *word;
    int score;
} LexiconEntry;

LexiconEntry lexicon[] = {
    {"good", 1},
    {"bad", -1},
    {"excellent", 2},
    {"terrible", -2},
    {"amazing", 3},
    {"awful", -3}
};

// Function to tokenize a string into an array of words
char **tokenize(char *str, int *num_tokens) {
    char **tokens = malloc(sizeof(char *) * 100);
    int i = 0;
    char *p = strtok(str, " ");
    while (p != NULL) {
        tokens[i++] = p;
        p = strtok(NULL, " ");
    }
    *num_tokens = i;
    return tokens;
}

// Function to calculate the sentiment score of a string
int sentiment_analysis(char *str) {
    int num_tokens;
    char **tokens = tokenize(str, &num_tokens);
    int score = 0;
    
    for (int i = 0; i < num_tokens; i++) {
        for (int j = 0; j < sizeof(lexicon) / sizeof(LexiconEntry); j++) {
            if (strcmp(tokens[i], lexicon[j].word) == 0) {
                score += lexicon[j].score;
            }
        }
    }

    free(tokens);
    return score;
}

// Function to demonstrate the sentiment analysis tool
void demo() {
    char *sentences[] = {
        "This movie is really good!",
        "The service was terrible.",
        "I had an amazing experience.",
        "The food was awful."
    };

    for (int i = 0; i < sizeof(sentences) / sizeof(char *); i++) {
        printf("Sentence: %s\n", sentences[i]);
        int sentiment = sentiment_analysis(sentences[i]);
        if (sentiment > 0) {
            printf("Sentiment: Positive\n");
        } else if (sentiment < 0) {
            printf("Sentiment: Negative\n");
        } else {
            printf("Sentiment: Neutral\n");
        }
        printf("\n");
    }
}

int main() {
    printf("Welcome to the C Sentiment Analysis Tool!\n");
    demo();
    return 0;
}