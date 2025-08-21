//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 1000
#define DELIMITER " \t\n\r\f\v"
#define DICTIONARY_FILE "dictionary.txt"

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word dictionary[MAX_DICTIONARY_SIZE];
int dictionary_size = 0;

void load_dictionary() {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Dictionary file not found.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, DELIMITER);
        while (word!= NULL) {
            strcpy(dictionary[dictionary_size].word, word);
            dictionary[dictionary_size].count = 1;
            dictionary_size++;
            word = strtok(NULL, DELIMITER);
        }
    }

    fclose(file);
}

int compare_words(const void *a, const void *b) {
    struct word *word1 = (struct word *)a;
    struct word *word2 = (struct word *)b;

    return strcmp(word1->word, word2->word);
}

void spell_check(char *text) {
    char *word = strtok(text, DELIMITER);
    while (word!= NULL) {
        struct word *found_word = bsearch(word, dictionary, dictionary_size, sizeof(struct word), compare_words);
        if (found_word == NULL) {
            printf("%s is not in the dictionary.\n", word);
        } else {
            found_word->count++;
        }

        word = strtok(NULL, DELIMITER);
    }
}

void print_dictionary() {
    qsort(dictionary, dictionary_size, sizeof(struct word), compare_words);

    printf("Dictionary:\n");
    for (int i = 0; i < dictionary_size; i++) {
        printf("%s %d\n", dictionary[i].word, dictionary[i].count);
    }
}

int main() {
    load_dictionary();

    char text[1000];
    printf("Enter text to spell check: ");
    fgets(text, 1000, stdin);

    spell_check(text);

    print_dictionary();

    return 0;
}