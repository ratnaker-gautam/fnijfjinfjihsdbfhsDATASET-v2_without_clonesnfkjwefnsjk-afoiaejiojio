//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} dictionary_entry;

dictionary_entry dict[MAX_DICTIONARY_SIZE];
int dict_size = 0;

void add_word(char *word) {
    int i = 0;
    for (i = 0; word[i] != '\0'; i++) {
        if (word[i] == ' ') {
            break;
        }
    }
    strncpy(dict[dict_size].word, word, i);
    dict[dict_size].frequency = 1;
    dict_size++;
}

int check_spelling(char *word) {
    int i = 0;
    for (i = 0; word[i] != '\0'; i++) {
        if (word[i] == ' ') {
            break;
        }
        if (word[i] != tolower(word[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char word[MAX_WORD_LENGTH];
    printf("Enter a word to check the spelling: ");
    fgets(word, MAX_WORD_LENGTH, stdin);
    word[strcspn(word, "\n")] = '\0'; // Remove the newline character

    add_word(word);

    printf("Is the word spelled correctly? ");
    if (check_spelling(word)) {
        printf("Yes, the word is spelled correctly.\n");
    } else {
        printf("No, the word is not spelled correctly. The correct spelling is: %s\n", dict[0].word);
    }

    return 0;
}