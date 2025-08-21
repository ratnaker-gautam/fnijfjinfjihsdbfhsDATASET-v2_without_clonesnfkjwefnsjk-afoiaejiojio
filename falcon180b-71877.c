//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage:./sentiment_analysis <filename>\n");
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    char line[256];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            char *word = strtok(token, "-");
            while (word!= NULL) {
                int len = strlen(word);
                if (len > MAX_WORD_LENGTH) {
                    len = MAX_WORD_LENGTH;
                }
                strncpy(words[hash(word)].word, word, len);
                words[hash(word)].count++;
                word = strtok(NULL, "-");
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    int total_words = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
            total_words += words[i].count;
        }
    }

    printf("Total words: %d\n", total_words);

    return 0;
}

int hash(char *word) {
    int hash = 0;
    while (*word) {
        hash = (hash * 31) ^ tolower(*word++);
    }
    return hash % MAX_WORDS;
}