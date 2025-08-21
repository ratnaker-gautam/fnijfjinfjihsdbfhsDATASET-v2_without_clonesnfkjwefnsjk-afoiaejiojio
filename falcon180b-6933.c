//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

void load_dictionary(Word dictionary[], int *size) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Error: Could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    int count = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        strcpy(dictionary[count].word, line);
        dictionary[count].is_correct = true;
        count++;
    }

    fclose(file);
    *size = count;
}

bool is_word_correct(Word dictionary[], int size, char word[MAX_WORD_LENGTH]) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return true;
        }
    }
    return false;
}

void spell_check(char text[MAX_WORD_LENGTH]) {
    int i, j, word_length;
    char word[MAX_WORD_LENGTH];
    Word dictionary[MAX_WORD_LENGTH];
    int dictionary_size;

    load_dictionary(dictionary, &dictionary_size);

    i = 0;
    while (text[i]!= '\0') {
        if (isalnum(text[i])) {
            word_length = 0;
            while (isalnum(text[i]) && word_length < MAX_WORD_LENGTH) {
                strncat(word, &text[i], 1);
                i++;
                word_length++;
            }
            word[word_length] = '\0';

            if (!is_word_correct(dictionary, dictionary_size, word)) {
                printf("Misspelled word: %s\n", word);
            }
        } else {
            i++;
        }
    }
}

int main() {
    char text[MAX_WORD_LENGTH] = "The quick brown fox jumps over the lazy dog.";
    spell_check(text);
    return 0;
}