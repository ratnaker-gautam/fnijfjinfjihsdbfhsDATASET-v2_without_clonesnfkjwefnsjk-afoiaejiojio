//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node {
    char* word;
    int count;
    struct node* next;
} node;

node* create_node(char* word) {
    node* new_node = (node*)malloc(sizeof(node));
    new_node->word = (char*)malloc(strlen(word) + 1);
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void insert_node(node** head, char* word) {
    node* new_node = create_node(word);
    if (*head == NULL) {
        *head = new_node;
        return;
    }

    node* current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

int count_words(node* head) {
    int count = 0;
    node* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void print_words(node* head) {
    node* current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

void free_list(node* head) {
    node* current = head;
    while (current != NULL) {
        node* next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

int main() {
    node* head = NULL;
    char buffer[1024];

    printf("Enter some text (enter \"quit\" to quit):\n");
    while (1) {
        printf("> ");
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, "quit\n") == 0) {
            break;
        }

        char* word = strtok(buffer, " ,.-!?\n");
        while (word != NULL) {
            word = tolower(word);
            insert_node(&head, word);
            word = strtok(NULL, " ,.-!?\n");
        }
    }

    printf("\nWord Frequency Count:\n");
    print_words(head);
    printf("\nTotal Words: %d\n", count_words(head));

    free_list(head);
    return 0;
}