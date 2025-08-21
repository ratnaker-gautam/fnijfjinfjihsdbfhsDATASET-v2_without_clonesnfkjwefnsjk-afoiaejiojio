//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: retro
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 1000
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} word_t;

void load_dictionary(word_t dictionary[], int *size) {
    FILE *fp = fopen(DICTIONARY_FILE, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    int count = 0;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character
        strcpy(dictionary[count].word, line);
        dictionary[count].is_correct = true;
        count++;
    }

    fclose(fp);

    *size = count;
}

bool is_word_correct(word_t dictionary[], int size, char word[]) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return true;
        }
    }

    return false;
}

void spell_check(char text[], word_t dictionary[], int size) {
    char word[MAX_WORD_LENGTH];
    int index = 0;
    while (index < strlen(text)) {
        if (isalnum(text[index])) {
            if (index == 0 ||!isalnum(text[index - 1])) { // start of a word
                strcpy(word, "");
                while (isalnum(text[index])) {
                    strcat(word, text[index]);
                    index++;
                }
                if (strlen(word) > 0 &&!is_word_correct(dictionary, size, word)) {
                    printf("Unknown word: %s\n", word);
                }
            }
        } else { // non-alphanumeric character
            index++;
        }
    }
}

int main() {
    word_t dictionary[MAX_DICTIONARY_SIZE];
    int dictionary_size;

    load_dictionary(dictionary, &dictionary_size);

    char text[1000];
    printf("Enter text to spell check:\n");
    fgets(text, 1000, stdin);

    spell_check(text, dictionary, dictionary_size);

    return 0;
}