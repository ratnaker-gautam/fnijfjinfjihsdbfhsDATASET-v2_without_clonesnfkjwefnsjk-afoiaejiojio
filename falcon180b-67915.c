//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define SPAM_THRESHOLD 0.8

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    char *word = strtok(line, ",.?!;:");
    int num_words = 0;
    WordCount words[MAX_WORDS];

    while (word!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: too many words in file\n");
            return 1;
        }

        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == num_words) {
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }

        word = strtok(NULL, ",.?!;:");
    }

    fclose(file);

    int total_words = num_words;
    int spam_words = 0;
    int ham_words = 0;

    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            double frequency = (double)words[i].count / total_words;
            if (frequency >= SPAM_THRESHOLD) {
                spam_words++;
            } else {
                ham_words++;
            }
        }
    }

    double spam_ratio = (double)spam_words / total_words;

    if (spam_ratio >= SPAM_THRESHOLD) {
        printf("Spam detected\n");
    } else {
        printf("No spam detected\n");
    }

    return 0;
}