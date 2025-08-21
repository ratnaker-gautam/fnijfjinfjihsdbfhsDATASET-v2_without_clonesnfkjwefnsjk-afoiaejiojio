//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_LEN 100

typedef struct {
    char *word;
    int score;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void load_words(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LEN];
    while (fgets(line, MAX_LEN, fp) != NULL) {
        char *word = strtok(line, " ");
        char *score = strtok(NULL, " ");
        if (word != NULL && score != NULL) {
            words[num_words].word = strdup(word);
            words[num_words].score = atoi(score);
            num_words++;
        }
    }

    fclose(fp);
}

int analyze_text(const char *text) {
    int score = 0;
    char *word = strtok(text, " ");
    while (word != NULL) {
        for (int i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                score += words[i].score;
            }
        }
        word = strtok(NULL, " ");
    }
    return score;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <words_file> <text_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    load_words(argv[1]);

    FILE *fp = fopen(argv[2], "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    char text[10000];
    fread(text, sizeof(text), 1, fp);
    fclose(fp);

    int score = analyze_text(text);
    printf("Sentiment score: %d\n", score);

    return EXIT_SUCCESS;
}