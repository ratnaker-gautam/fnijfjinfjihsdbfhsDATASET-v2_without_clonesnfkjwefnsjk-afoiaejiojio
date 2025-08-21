//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int score;
} Word;

const int NUM_EMOTIONS = 6;
const int JOY[] = { 1, 2, 3, 4, 1, 2 };
const int TRAGEDY[] = { -1, -2, -3, -4, -1, -2 };
const int NEUTRAL[] = { 0, 0, 0, 0, 0, 0 };

Word words[MAX_WORDS];
int num_words = 0;

void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        char line[100];
        while (fgets(line, sizeof(line), file)) {
            int len = strlen(line);
            if (len > WORD_LENGTH) continue;
            strcpy(words[num_words].word, line);
            num_words++;
        }
        fclose(file);
    }
}

void analyze_sentiment(const char *text) {
    int num_joy_words = 0;
    int num_neutral_words = 0;
    int num_tragedy_words = 0;

    for (int i = 0; i < num_words; i++) {
        int len = strlen(text);
        int pos = 0;
        while ((pos = strstr(&text[pos], words[i].word)) != NULL) {
            if (pos > 0 && isalpha(text[pos-1])) continue;
            if (pos < len-strlen(words[i].word)+1) {
                if (strcasecmp(words[i].word+strlen(words[i].word)-1, "s") == 0) {
                    if (strchr("aeiou", text[pos-1]) != NULL) {
                        num_joy_words++;
                    } else {
                        num_tragedy_words++;
                    }
                } else {
                    if (strchr("aeiou", text[pos-1]) != NULL) {
                        num_joy_words++;
                    } else {
                        num_neutral_words++;
                    }
                }
                pos += strlen(words[i].word);
            }
        }
    }

    int total_score = num_joy_words * JOY[NUM_EMOTIONS-1] +
                      num_neutral_words * NEUTRAL[NUM_EMOTIONS-1] +
                      num_tragedy_words * TRAGEDY[NUM_EMOTIONS-1];

    printf("Sentiment score: %d\n", total_score);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <text>\n", argv[0]);
        return 1;
    }

    load_dictionary("dictionary.txt");

    const char *text = argv[1];
    analyze_sentiment(text);

    return 0;
}