//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node{
    char *word;
    int count;
    struct node *next;
} node;

node *head = NULL;

int compare(const void *a, const void *b) {
    return strcmp(((node *)a)->word, ((node *)b)->word);
}

void insert(char *word) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        node *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void count_words(char *text) {
    char *word = strtok(text, " ,;.-!?\n");
    while (word != NULL) {
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        insert(word);
        word = strtok(NULL, " ,;.-!?\n");
    }
}

void print_words() {
    node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

int main() {
    char text[] = "This is a sample text to count the frequency of words. This text contains multiple sentences with different words. The words are separated by spaces, commas, periods, and other punctuation marks.";
    count_words(text);
    qsort(head, sizeof(head), sizeof(node), compare);
    print_words();
    return 0;
}