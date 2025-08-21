//Falcon-180B DATASET v1.0 Category: Text processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_NUM_SENTENCES 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *sentence) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            sentence[i++] = tolower(ch);
        } else if (isspace(ch)) {
            sentence[i] = '\0';
            i = 0;
        }
    }

    if (i > 0) {
        sentence[i] = '\0';
    }
}

void count_words(char *sentence, WordCount *word_counts, int num_sentences) {
    char *token;
    int i;

    token = strtok(sentence, " ");
    while (token!= NULL) {
        for (i = 0; i < num_sentences; i++) {
            if (strcmp(token, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }

        if (i == num_sentences) {
            if (num_sentences >= MAX_NUM_SENTENCES) {
                printf("Error: Maximum number of sentences reached.\n");
                exit(1);
            }

            strcpy(word_counts[num_sentences].word, token);
            word_counts[num_sentences].count = 1;
            num_sentences++;
        }

        token = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *word_counts, int num_sentences) {
    int i;

    for (i = 0; i < num_sentences; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char sentence[MAX_SENTENCE_LENGTH];
    WordCount word_counts[MAX_NUM_SENTENCES];
    int num_sentences = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        read_file(file, sentence);
        count_words(sentence, word_counts, num_sentences);
    }

    fclose(file);

    print_word_counts(word_counts, num_sentences);

    return 0;
}