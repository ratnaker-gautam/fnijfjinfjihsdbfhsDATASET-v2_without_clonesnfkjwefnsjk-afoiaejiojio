//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for each node of the linked list
typedef struct Node {
    char character[50];  // To represent the character in our tale
    struct Node *next;   // Pointer to the next node
} Node;

// Function to create a new node
Node* createNode(const char *character) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode != NULL) {
        strcpy(newNode->character, character);
        newNode->next = NULL;
    }
    return newNode;
}

// Function to insert a character into the linked list
void insertCharacter(Node **head, const char *character) {
    Node *newNode = createNode(character);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node *temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Function to display the linked list
void displayCharacters(Node *head) {
    printf("The tale unfolds with:\n");
    while (head != NULL) {
        printf("%s\n", head->character);
        head = head->next;
    }
}

// Function to free the linked list
void freeList(Node *head) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Function to delete a character from the list
void deleteCharacter(Node **head, const char *character) {
    Node *temp = *head, *prev = NULL;

    while (temp != NULL && strcmp(temp->character, character) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return; // Character not found

    if (prev == NULL) {
        *head = temp->next; // Character found at head
    } else {
        prev->next = temp->next; // Bypass the deleted character
    }
    
    free(temp);
    printf("Alas! The noble %s has departed.\n", character);
}

// Main function to demonstrate linked list operations
int main() {
    Node *characters = NULL; // Head of the linked list

    // Insert characters into the linked list
    insertCharacter(&characters, "Romeo");
    insertCharacter(&characters, "Juliet");
    insertCharacter(&characters, "Mercutio");
    insertCharacter(&characters, "Tyblt");
    insertCharacter(&characters, "Paris");

    // Display all characters
    displayCharacters(characters);

    // Delete Paris from the list
    deleteCharacter(&characters, "Paris");

    // Display characters again after deletion
    displayCharacters(characters);

    // Clean up memory
    freeList(characters);
    printf("Thus the stage is cleared and the tale rests.\n");

    return 0;
}