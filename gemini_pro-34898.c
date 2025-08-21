//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct word_node {
    char *word;
    int count;
    struct word_node *next;
};

struct word_node *head = NULL;

void add_word(char *word) {
    struct word_node *new_node = (struct word_node *)malloc(sizeof(struct word_node));
    new_node->word = (char *)malloc(strlen(word) + 1);
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        struct word_node *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void count_words(char *text) {
    char *word = strtok(text, " ,.;:?!");
    while (word != NULL) {
        word = tolower(word);
        add_word(word);
        word = strtok(NULL, " ,.;:?!");
    }
}

void print_words() {
    struct word_node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";
    count_words(text);
    print_words();
    return 0;
}