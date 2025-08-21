//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int score;
} Word;

Word dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open dictionary file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        size_t len = strlen(line);
        if (len > WORD_LENGTH) {
            fprintf(stderr, "Warning: Word '%s' is too long\n", line);
            continue;
        }

        strcpy(dictionary[num_words].word, line);
        dictionary[num_words].score = 0;
        num_words++;
    }

    fclose(file);
}

int get_sentiment(const char *text) {
    int length = strlen(text);
    int total_score = 0;

    for (int i = 0; i < num_words; i++) {
        int start = 0;
        int end = i < length - strlen(dictionary[i].word) ? i : length - strlen(dictionary[i].word);

        while (start + strlen(dictionary[i].word) <= length &&
               strncmp(text + start, dictionary[i].word, strlen(dictionary[i].word)) == 0) {

            total_score += dictionary[i].score;
            start += strlen(dictionary[i].word) + 1;
        }
    }

    return total_score;
}

void process_text(const char *text) {
    int sentiment = get_sentiment(text);
    printf("Text: %s\nSentiment Score: %d\n", text, sentiment);
}

int main(int argc, const char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = "dictionary.txt";
    load_dictionary(filename);

    process_text(argv[1]);

    return EXIT_SUCCESS;
}

// Dictionary file format: one word per line