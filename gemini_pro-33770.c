//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A node in the linked list to store a word and its count
struct node {
    char *word;
    int count;
    struct node *next;
};

// Create a new node with the given word and count
struct node *new_node(char *word, int count) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->word = strdup(word);
    new_node->count = count;
    new_node->next = NULL;
    return new_node;
}

// Insert a new node into the linked list in alphabetical order
void insert_node(struct node **head, struct node *new_node) {
    if (*head == NULL || strcmp(new_node->word, (*head)->word) < 0) {
        new_node->next = *head;
        *head = new_node;
    } else {
        struct node *current = *head;
        while (current->next != NULL && strcmp(new_node->word, current->next->word) > 0) {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
}

// Count the number of occurrences of each word in the given text
struct node *count_words(char *text) {
    char *word;
    struct node *head = NULL;

    // Tokenize the text into words
    while ((word = strtok(text, " ,.;!?")) != NULL) {
        // Convert the word to lowercase
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        // Search for the word in the linked list
        struct node *current = head;
        while (current != NULL && strcmp(word, current->word) != 0) {
            current = current->next;
        }

        // If the word was not found, create a new node for it
        if (current == NULL) {
            insert_node(&head, new_node(word, 1));
        } else {
            // If the word was found, increment its count
            current->count++;
        }
    }

    return head;
}

// Print the words and their counts in alphabetical order
void print_words(struct node *head) {
    struct node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

// Free the memory allocated for the linked list
void free_list(struct node *head) {
    struct node *current = head;
    while (current != NULL) {
        struct node *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

int main() {
    // Get the text from the user
    char text[10000];
    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);

    // Count the words in the text
    struct node *head = count_words(text);

    // Print the words and their counts
    print_words(head);

    // Free the memory allocated for the linked list
    free_list(head);

    return 0;
}