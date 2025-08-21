//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define SENTIMENT_THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return wc2->count - wc1->count;
}

void process_sentence(char *sentence, WordCount *word_counts) {
    char *token;
    int i;

    token = strtok(sentence, " ");
    while (token!= NULL) {
        i = 0;
        while (isalpha(token[i])) {
            if (i < MAX_WORD_LENGTH - 1) {
                word_counts[i].word[i] = tolower(token[i]);
                i++;
            } else {
                break;
            }
        }
        word_counts[i].word[i] = '\0';
        word_counts[i].count++;
        token = strtok(NULL, " ");
    }
}

int main() {
    FILE *input_file;
    char sentence[MAX_SENTENCE_LENGTH];
    WordCount word_counts[MAX_WORD_LENGTH];
    int i, j;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Failed to open input file.\n");
        exit(1);
    }

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word_counts[i].count = 0;
        strcpy(word_counts[i].word, "");
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        process_sentence(sentence, word_counts);
    }

    fclose(input_file);

    qsort(word_counts, MAX_WORD_LENGTH, sizeof(WordCount), compare);

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}