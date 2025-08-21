//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 100000

typedef struct word {
    char *word;
    bool is_correct;
} Word;

typedef struct node {
    struct node *next;
    Word *word;
} Node;

Node *dictionary = NULL;
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_DICTIONARY_SIZE) {
        printf("Error: Dictionary is full.\n");
        return;
    }

    Word *new_word = malloc(sizeof(Word));
    new_word->word = strdup(word);
    new_word->is_correct = true;

    Node *new_node = malloc(sizeof(Node));
    new_node->word = new_word;
    new_node->next = dictionary;
    dictionary = new_node;

    num_words++;
}

bool is_word_correct(char *word) {
    Node *current_node = dictionary;

    while (current_node!= NULL) {
        Word *current_word = current_node->word;

        if (strcmp(word, current_word->word) == 0) {
            return current_word->is_correct;
        }

        current_node = current_node->next;
    }

    return false;
}

void print_suggestions(char *word) {
    Node *current_node = dictionary;

    while (current_node!= NULL) {
        Word *current_word = current_node->word;

        if (strcmp(word, current_word->word)!= 0) {
            printf("%s\n", current_word->word);
        }

        current_node = current_node->next;
    }
}

int main() {
    char text[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];

    printf("Enter text to spell check:\n");
    fgets(text, MAX_WORD_LENGTH, stdin);

    char *token = strtok(text, " ");

    while (token!= NULL) {
        if (strlen(token) > 0) {
            bool is_correct = is_word_correct(token);

            if (!is_correct) {
                printf("Possible misspelling: %s\n", token);
                print_suggestions(token);
            }
        }

        token = strtok(NULL, " ");
    }

    return 0;
}