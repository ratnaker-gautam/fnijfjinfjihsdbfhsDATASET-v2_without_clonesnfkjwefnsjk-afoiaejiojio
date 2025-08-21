//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: Claude Shannon
// Claude Shannon's Sentiment Analysis Tool

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLEN 1024
#define NUM_WORDS 1000

typedef struct {
    char *word;
    int count;
} word_count;

word_count words[NUM_WORDS];
int num_words = 0;

void load_words(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char buffer[MAXLEN];
    while (fgets(buffer, MAXLEN, fp) != NULL) {
        char *word = strtok(buffer, " ,\n");
        if (word != NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                words[num_words].word = strdup(word);
                words[num_words].count = 1;
                num_words++;
            }
        }
    }

    fclose(fp);
}

int analyze_text(char *text) {
    int score = 0;
    char *word = strtok(text, " ,\n");
    while (word != NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                score += words[i].count;
                break;
            }
        }
        word = strtok(NULL, " ,\n");
    }
    return score;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <wordlist> <text>\n", argv[0]);
        exit(1);
    }

    load_words(argv[1]);
    int score = analyze_text(argv[2]);
    printf("Sentiment score: %d\n", score);
    return 0;
}