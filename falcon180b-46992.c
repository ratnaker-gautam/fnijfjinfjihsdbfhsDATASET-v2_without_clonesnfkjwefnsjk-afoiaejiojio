//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    bool is_correct;
} Word;

void load_words(Word words[]) {
    FILE *fp;
    char line[MAX_WORD_LEN];
    int i = 0;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0';

        if (i >= MAX_WORDS) {
            printf("Error: Maximum number of words exceeded.\n");
            exit(2);
        }

        strcpy(words[i].word, line);
        words[i].is_correct = true;
        i++;
    }

    fclose(fp);
}

void check_spelling(char word[], Word words[]) {
    int i;
    bool is_correct = true;

    if (strlen(word) > MAX_WORD_LEN) {
        printf("Error: Word is too long.\n");
        return;
    }

    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            printf("Error: Word contains non-alphabetic characters.\n");
            return;
        }
    }

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word, words[i].word) == 0) {
            is_correct = words[i].is_correct;
            break;
        }
    }

    if (is_correct) {
        printf("Word is correct.\n");
    } else {
        printf("Word is incorrect.\n");
    }
}

int main() {
    Word words[MAX_WORDS];
    char word[MAX_WORD_LEN];

    load_words(words);

    while (true) {
        printf("Enter a word to check spelling: ");
        scanf("%s", word);

        check_spelling(word, words);
    }

    return 0;
}