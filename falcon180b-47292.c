//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word(char* word, WordCount* word_counts, int count) {
    int i;
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count += count;
            return;
        }
    }
    if (word_counts[i].count == 0) {
        strcpy(word_counts[i].word, word);
        word_counts[i].count = count;
    }
}

void print_word_counts(WordCount* word_counts, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE* file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORD_COUNT];
    int count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                int len = strlen(token);
                if (len > MAX_WORD_LENGTH) {
                    len = MAX_WORD_LENGTH;
                }
                strncpy(word, token, len);
                word[len] = '\0';
                add_word(word, word_counts, 1);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
    print_word_counts(word_counts, count);

    return 0;
}