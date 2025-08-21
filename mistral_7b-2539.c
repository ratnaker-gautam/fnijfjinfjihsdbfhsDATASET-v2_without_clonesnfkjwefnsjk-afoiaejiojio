//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORDS];
    int count;
} Word;

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int count_words(FILE *file, Word words[MAX_WORDS]) {
    int word_count = 0;
    char line[MAX_LINE_LENGTH];
    char *token;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        to_lower(line);
        token = strtok(line, " ,.\t\n");
        while (token) {
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(words[word_count].word, token);
                words[word_count++].count = 1;
            }
            token = strtok(NULL, " ,.\t\n");
        }
    }

    return word_count;
}

void remove_duplicates(Word words[MAX_WORDS], int word_count) {
    int i = 0, j;

    for (i = 0; i < word_count - 1; i++) {
        for (j = i + 1; j < word_count; j++) {
            if (strcmp(words[i].word, words[j].word) == 0 && words[i].count < words[j].count) {
                strcpy(words[i].word, words[j].word);
                words[i].count += words[j].count;
                memmove(&words[j], &words[j + 1], sizeof(Word) * (word_count - j));
                word_count--;
                j--;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    Word words[MAX_WORDS];
    int word_count;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    word_count = count_words(file, words);
    remove_duplicates(words, word_count);

    printf("Word count: %d\n", word_count);
    printf("Unique words and their frequency:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}