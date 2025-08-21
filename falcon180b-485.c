//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *buffer, int max_size) {
    int ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (i >= max_size) {
            printf("Error: Buffer overflow.\n");
            exit(1);
        }
        buffer[i++] = ch;
    }
    buffer[i] = '\0';
}

char *tokenize(char *sentence) {
    char *token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        token = strtok(NULL, ",.?!;:");
    }
    return sentence;
}

void count_words(char *sentence, WordCount *word_counts) {
    char *token;
    token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            strcpy(word_counts[i].word, token);
            word_counts[i].count = 1;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

int main() {
    FILE *file;
    char buffer[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORDS];
    int i;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(word_counts[i].word, "");
        word_counts[i].count = 0;
    }

    while (fgets(buffer, MAX_WORD_LENGTH, file)!= NULL) {
        char *sentence = tokenize(buffer);
        count_words(sentence, word_counts);
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_counts[i].word, "")!= 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}