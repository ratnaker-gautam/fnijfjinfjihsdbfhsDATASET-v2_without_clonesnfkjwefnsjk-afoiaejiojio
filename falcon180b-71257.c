//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct sentence {
    int length;
    char *words[MAX_WORDS];
};

struct sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char *sentence) {
    int i = 0;
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        if (i >= MAX_WORDS) {
            printf("Error: Sentence contains too many words.\n");
            exit(1);
        }
        if (strlen(word) >= MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            exit(1);
        }
        sentences[num_sentences].words[i] = malloc(strlen(word) + 1);
        strcpy(sentences[num_sentences].words[i], word);
        i++;
        word = strtok(NULL, " ");
    }
    sentences[num_sentences].length = i;
    num_sentences++;
}

void analyze_sentiment() {
    int i, j, k;
    for (i = 0; i < num_sentences; i++) {
        int positive = 0;
        int negative = 0;
        for (j = 0; j < sentences[i].length; j++) {
            for (k = 0; k < num_sentences; k++) {
                if (i == k)
                    continue;
                if (strcmp(sentences[i].words[j], sentences[k].words[0]) == 0) {
                    positive++;
                } else if (strcmp(sentences[i].words[j], sentences[k].words[0]) == 0) {
                    negative++;
                }
            }
        }
        if (positive > negative) {
            printf("Sentence %d is positive.\n", i + 1);
        } else if (negative > positive) {
            printf("Sentence %d is negative.\n", i + 1);
        } else {
            printf("Sentence %d is neutral.\n", i + 1);
        }
    }
}

int main() {
    char input[1024];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        add_sentence(input);
    }
    analyze_sentiment();
    return 0;
}