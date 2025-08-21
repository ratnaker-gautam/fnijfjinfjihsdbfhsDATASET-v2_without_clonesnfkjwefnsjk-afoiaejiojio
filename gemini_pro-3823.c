//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_SENTIMENT_SCORE 100

typedef struct {
    char *word;
    int sentiment_score;
} Word;

Word words[MAX_WORDS];
int num_words;

void load_words() {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        perror("Error opening words.txt");
        exit(EXIT_FAILURE);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, " ");
        char *sentiment_score = strtok(NULL, " ");
        if (word != NULL && sentiment_score != NULL) {
            words[num_words].word = strdup(word);
            words[num_words].sentiment_score = atoi(sentiment_score);
            num_words++;
        }
    }

    fclose(file);
}

int get_sentiment_score(char *text) {
    int sentiment_score = 0;
    char *word = strtok(text, " ");
    while (word != NULL) {
        for (int i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                sentiment_score += words[i].sentiment_score;
                break;
            }
        }
        word = strtok(NULL, " ");
    }
    return sentiment_score;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <text>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    load_words();

    int sentiment_score = get_sentiment_score(argv[1]);
    printf("Sentiment score: %d\n", sentiment_score);

    return EXIT_SUCCESS;
}