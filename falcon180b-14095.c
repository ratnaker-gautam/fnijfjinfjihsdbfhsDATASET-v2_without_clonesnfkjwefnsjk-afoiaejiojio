//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void init_word_counts(WordCount *word_counts) {
    memset(word_counts, 0, sizeof(WordCount) * MAX_WORDS);
}

void add_word(WordCount *word_counts, char *word) {
    int i = 0;
    while (i < MAX_WORDS && word_counts[i].count > 0) {
        i++;
    }
    if (i == MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strncpy(word_counts[i].word, word, MAX_WORD_LENGTH);
    word_counts[i].count++;
}

void print_word_counts(WordCount *word_counts) {
    printf("Word\t\tCount\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s\t\t%d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    WordCount word_counts[MAX_WORDS];
    init_word_counts(word_counts);

    char word[MAX_WORD_LENGTH];
    char *token;
    while ((token = strtok(NULL, " \t\n\r\f\v"))!= NULL) {
        if (strlen(token) > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            fclose(file);
            return 1;
        }
        strcpy(word, token);
        for (int i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        add_word(word_counts, word);
    }

    print_word_counts(word_counts);

    fclose(file);
    return 0;
}