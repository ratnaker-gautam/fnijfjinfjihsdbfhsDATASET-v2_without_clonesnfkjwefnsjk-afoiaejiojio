//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_SIZE 50
#define VOCAB_SIZE 1000

typedef struct {
    char word[WORD_SIZE];
    int score;
} Word;

Word vocab[VOCAB_SIZE];
int num_words;

int init_vocab() {
    FILE *fp = fopen("vocab.txt", "r");
    if (!fp) {
        printf("Error: Could not open vocabulary file.\n");
        return 1;
    }

    num_words = 0;
    while (fscanf(fp, "%s%*c%d", vocab[num_words].word, &vocab[num_words].score) != EOF) {
        num_words++;
    }

    fclose(fp);
    return 0;
}

int get_sentiment(char *text) {
    int total_score = 0;
    char *token;
    int num_tokens = 0;

    token = strtok(text, " .,!?:;");
    while (token != NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, vocab[i].word) == 0) {
                total_score += vocab[i].score;
                break;
            }
        }
        if (i == num_words) {
            // Unknown word, assume neutral score
            total_score += 0;
        }

        token = strtok(NULL, " .,!?:;");
        num_tokens++;
    }

    // Adjust score based on number of tokens
    total_score += num_tokens * 5;

    return total_score;
}

int main() {
    char text[100];
    int sentiment_score;

    if (init_vocab()) {
        return 1;
    }

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    text[strlen(text) - 1] = '\0'; // Remove newline character

    sentiment_score = get_sentiment(text);

    printf("Sentiment score: %d\n", sentiment_score);

    // Determine sentiment based on score
    if (sentiment_score > 50) {
        printf("You seem very happy!\n");
    } else if (sentiment_score > 20) {
        printf("You seem neutral.\n");
    } else {
        // Shocked style
        printf("WHAT THE %s!!! YOUR TEXT IS VERY SAD.\n", vocab[0].word); // Assume "very" has a score of 10
    }

    return 0;
}