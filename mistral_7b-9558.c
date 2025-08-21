//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int frequency;
} Word;

void to_runes(char *text, char runes[][3]) {
    int i, j;
    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; runes[j][0] != '\0'; j++) {
            if (tolower(text[i]) == runes[j][1]) {
                text[i] = runes[j][0];
                break;
            }
        }
    }
}

int main() {
    Word words[MAX_WORDS];
    int num_words = 0;
    char input[1000];
    char runes[MAX_WORDS][3] = {
        {'a', '╬', 'e', '╭'}, {'i', '╮', 'o', '╯'}, {'u', '╰', 'ü', '╱'},
        {' ', ' ', '.', ' '}, {' ', ' ', ':', ' '}, {' ', ' ', '!', ' '},
        {' ', ' ', '?', ' '}, {' ', ' ', '(', ' '}, {' ', ' ', ')', ' '},
        {' ', ' ', '-', ' '}, {' ', ' ', '_', ' '}, {' ', ' ', ',', ' '}
    };

    printf("Enter the text to be summarized: ");
    fgets(input, sizeof(input), stdin);

    to_runes(input, runes);

    char current_word[WORD_LENGTH];
    int current_word_index = -1;

    for (int i = 0; i < strlen(input); i++) {
        if (isspace(input[i])) {
            if (current_word_index != -1) {
                strcpy(words[current_word_index].word, current_word);
                words[current_word_index].frequency++;
                current_word_index = -1;
            }
            continue;
        }

        strcat(current_word, &input[i]);
        if (strlen(current_word) >= WORD_LENGTH) {
            strcpy(words[num_words++].word, current_word);
            current_word_index = num_words - 1;
            current_word[0] = '\0';
        }
    }

    if (strlen(current_word) > 0) {
        strcpy(words[num_words++].word, current_word);
    }

    printf("\nThe most frequent words are:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}