//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Node structure for the linked list
struct Node {
    char* word;
    int count;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(char* word) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->word = (char*)malloc(strlen(word) + 1);
    strcpy(newNode->word, word);
    newNode->count = 1;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a node into the linked list
void insertNode(struct Node** head, struct Node* newNode) {
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct Node* current = *head;
        while (current->next != NULL) {
            if (strcmp(current->word, newNode->word) == 0) {
                current->count++;
                free(newNode->word);
                free(newNode);
                return;
            }
            current = current->next;
        }
        current->next = newNode;
    }
}

// Function to print the linked list
void printList(struct Node* head) {
    struct Node* current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

// Function to summarize the text
void summarizeText(char* text) {
    // Create a linked list to store the words and their counts
    struct Node* head = NULL;
    
    // Tokenize the text and insert the words into the linked list
    char* token = strtok(text, " ,.-?!:;");
    while (token != NULL) {
        // Convert the token to lowercase
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }
        
        // Create a new node for the token
        struct Node* newNode = createNode(token);
        
        // Insert the node into the linked list
        insertNode(&head, newNode);
        
        // Get the next token
        token = strtok(NULL, " ,.-?!:;");
    }
    printf("\n#### Summary: ####\n");
    // Print the top 10 words and their counts
    int count = 0;
    struct Node* current = head;
    while (current != NULL && count < 10) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
        count++;
    }
    
    // Free the linked list
    current = head;
    struct Node* next;
    while (current != NULL) {
        next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

int main() {
    char text[] = "This is a sample text to summarize. This text contains multiple sentences and words. The goal of the summary is to extract the most important words and their frequencies from the text.";
    summarizeText(text);
    return 0;
}