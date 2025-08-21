//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node;

node *head = NULL;

void addWord(char *word) {
    node *curr = head;
    while (curr != NULL) {
        if (strcmp(curr->word, word) == 0) {
            curr->count++;
            return;
        }
        curr = curr->next;
    }
    node *new = malloc(sizeof(node));
    new->word = malloc(strlen(word) + 1);
    strcpy(new->word, word);
    new->count = 1;
    new->next = head;
    head = new;
}

void printWords() {
    node *curr = head;
    while (curr != NULL) {
        printf("%s: %d\n", curr->word, curr->count);
        curr = curr->next;
    }
}

int main() {
    // Initialize the corpus
    char *corpus[] = {
        "Artificial intelligence is the simulation of human intelligence processes by machines, especially computer systems.",
        "Artificial intelligence is a branch of computer science that seeks to understand and create intelligent agents, which are systems that can reason, learn, and act autonomously.",
        "Artificial intelligence has the potential to revolutionize many industries, including healthcare, finance, and transportation.",
        "Artificial intelligence is still a relatively young field, but it is rapidly growing and has the potential to change the world in profound ways.",
        "Artificial intelligence is a powerful tool that can be used for good or for evil, and it is important to use it responsibly."
    };

    // Add each word in the corpus to the count table
    for (int i = 0; i < sizeof(corpus) / sizeof(char *); i++) {
        char *word = strtok(corpus[i], " ,.-");
        while (word != NULL) {
            addWord(word);
            word = strtok(NULL, " ,.-");
        }
    }

    // Print the word frequencies
    printWords();

    return 0;
}