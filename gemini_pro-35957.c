//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char *word;
    int count;
    struct node *next;
};

struct node *head = NULL;

void add_word(char *word) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = head;
    head = new_node;
}

void add_count(char *word) {
    struct node *current = head;
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            return;
        }
        current = current->next;
    }
    add_word(word);
}

void print_words() {
    struct node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

int main() {
    char *text = "This is a sample text to test the word count tool. This text contains multiple instances of the same words, such as 'This', 'is', and 'a'. The word 'This' appears three times, the word 'is' appears twice, and the word 'a' appears four times.";
    char *words = strtok(text, " ");
    while (words != NULL) {
        add_count(words);
        words = strtok(NULL, " ");
    }
    print_words();
    return 0;
}