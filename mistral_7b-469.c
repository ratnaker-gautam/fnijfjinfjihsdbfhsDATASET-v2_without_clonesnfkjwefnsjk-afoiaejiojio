//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 1024
#define MAX_WORD_SIZE 64
#define MAX_NUM_WORDS 256

// Struct for a single word
typedef struct Word {
    char text[MAX_WORD_SIZE];
    int count;
} Word;

// Struct for storing the entire word list
typedef struct WordList {
    Word words[MAX_NUM_WORDS];
    int num_words;
} WordList;

// Function to check if a character is alphabet
int is_alpha(char c) {
    return (isalpha(c) || isalpha(tolower(c)));
}

// Function to split a string into words
void split_word(char *str, Word *word_list, int *num_words) {
    int i = 0;
    int word_index = 0;
    int in_word = 0;

    for (; *str != '\0'; ++str) {
        if (is_alpha(*str)) {
            if (!in_word) {
                strcpy(word_list[word_index].text, str);
                in_word = 1;
                word_index++;
            }
            word_list[word_index].count++;
        } else if (in_word) {
            in_word = 0;
        }

        if (word_index >= MAX_NUM_WORDS) {
            fprintf(stderr, "Too many words in input\n");
            exit(EXIT_FAILURE);
        }
    }

    if (in_word) {
        word_list[word_index].count++;
        (*num_words)++;
    }
}

// Function to print out the word list
void print_word_list(WordList *word_list) {
    int i;

    for (i = 0; i < word_list->num_words; ++i) {
        printf("%s: %d\n", word_list->words[i].text, word_list->words[i].count);
    }
}

// Main function
int main(void) {
    char input[MAX_INPUT_SIZE];
    WordList word_list;
    int num_words;

    printf("Futuristic Text Analyzer v1.0\n");
    printf("Type a sentence or a phrase and press enter to analyze it.\n");

    while (fgets(input, MAX_INPUT_SIZE, stdin) != NULL) {
        num_words = 0;
        split_word(input, word_list.words, &num_words);
        word_list.num_words = num_words;
        print_word_list(&word_list);

        memset(input, 0, MAX_INPUT_SIZE);
        memset(word_list.words, 0, sizeof(Word) * MAX_NUM_WORDS);
    }

    return EXIT_SUCCESS;
}