//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 50
#define MAX_DICTIONARY_SIZE 100

typedef struct Word {
    char word[MAX_WORD_SIZE];
    char translation[MAX_WORD_SIZE];
} Word;

Word dictionary[MAX_DICTIONARY_SIZE];
int dictionary_size = 0;

void add_word(char *word, char *translation) {
    if (dictionary_size >= MAX_DICTIONARY_SIZE) {
        fprintf(stderr, "Dictionary is full.\n");
        return;
    }

    strcpy(dictionary[dictionary_size].word, word);
    strcpy(dictionary[dictionary_size].translation, translation);
    dictionary_size++;
}

int find_word(char *word) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return i;
        }
    }

    return -1;
}

void translate_alien_language(char *input) {
    char words[10][MAX_WORD_SIZE];
    char *token = strtok(input, " ");
    int index = 0;

    while (token != NULL) {
        strcpy(words[index], token);
        index++;
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < index; i++) {
        int word_index = find_word(words[i]);
        if (word_index >= 0) {
            printf("%s: %s\n", words[i], dictionary[word_index].translation);
        } else {
            printf("%s: Unknown\n", words[i]);
        }
    }
}

int main() {
    add_word("Gxkjg", "Hello");
    add_word("Pltf", "World");
    add_word("Qwzqz", "How");
    add_word("Ertf", "Are");
    add_word("Sdwq", "You");

    char input[100];
    printf("Enter a sentence in Alien Language: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    translate_alien_language(input);

    return 0;
}