//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

void load_dictionary(Dictionary *dictionary, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading dictionary file.\n");
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        Word w = {
           .word = word,
           .is_correct = 1
        };
        dictionary_add(dictionary, w);
    }

    fclose(file);
}

void dictionary_add(Dictionary *dictionary, Word word)
{
    if (dictionary->size >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full.\n");
        return;
    }

    strcpy(dictionary->words[dictionary->size].word, word.word);
    dictionary->words[dictionary->size].is_correct = word.is_correct;
    dictionary->size++;
}

void spell_check(Dictionary *dictionary, FILE *file)
{
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        Word *match = NULL;

        for (int i = 0; i < dictionary->size; i++) {
            if (strcmp(dictionary->words[i].word, word) == 0) {
                match = &dictionary->words[i];
                break;
            }
        }

        if (match == NULL) {
            printf("%s: Not found in dictionary.\n", word);
        } else if (match->is_correct == 0) {
            printf("%s: Incorrect spelling.\n", word);
        }
    }
}

int main()
{
    Dictionary dictionary = {0};
    load_dictionary(&dictionary, "dictionary.txt");

    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    spell_check(&dictionary, input_file);

    fclose(input_file);

    return 0;
}