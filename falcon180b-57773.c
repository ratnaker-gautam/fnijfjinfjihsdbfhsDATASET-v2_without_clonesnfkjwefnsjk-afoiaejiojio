//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

void load_words(Word words[], int *num_words) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open words.txt.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) > 0) {
            strcpy(words[*num_words].word, line);
            words[*num_words].is_correct = true;
            (*num_words)++;
        }
    }

    fclose(file);
}

void check_spelling(char word[], Word words[], int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            printf("%s is spelled correctly.\n", word);
            return;
        }
    }

    printf("%s is spelled incorrectly.\n", word);
}

int main() {
    Word words[MAX_WORDS];
    int num_words = 0;

    load_words(words, &num_words);

    char input[MAX_WORD_LENGTH];
    while (true) {
        printf("Enter a word to check spelling: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        }

        check_spelling(input, words, num_words);
    }

    return 0;
}