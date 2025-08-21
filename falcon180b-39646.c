//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Node structure for linked list
typedef struct node {
    char word[100];
    int count;
    struct node *next;
} Node;

// Function to create a new node
Node* create_node(char* word) {
    Node* new_node = malloc(sizeof(Node));
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

// Function to add a word to the linked list
void add_word(Node** head, char* word) {
    Node* new_node = *head;

    // Check if the word already exists in the list
    while (new_node!= NULL && strcmp(new_node->word, word)!= 0) {
        new_node = new_node->next;
    }

    // If the word does not exist, create a new node and add it to the list
    if (new_node == NULL) {
        new_node = create_node(word);
        new_node->next = *head;
        *head = new_node;
    } else {
        // If the word already exists, increment its count
        new_node->count++;
    }
}

// Function to print the frequency of each word
void print_frequency(Node* head) {
    while (head!= NULL) {
        printf("%s: %d\n", head->word, head->count);
        head = head->next;
    }
}

int main() {
    char text[1000000];
    FILE* file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    int file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    fread(text, file_size, 1, file);
    fclose(file);

    Node* head = NULL;

    // Convert all characters to lowercase
    for (int i = 0; i < file_size; i++) {
        if (isalpha(text[i])) {
            text[i] = tolower(text[i]);
        }
    }

    // Split the text into words
    char* word = strtok(text, ",.!?;:");
    while (word!= NULL) {
        add_word(&head, word);
        word = strtok(NULL, ",.!?;:");
    }

    // Print the frequency of each word
    print_frequency(head);

    return 0;
}