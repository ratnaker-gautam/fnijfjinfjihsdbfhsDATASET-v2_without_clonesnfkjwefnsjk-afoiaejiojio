//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Node structure for our magical fantasy linked list
typedef struct Node {
    char *spellName;
    struct Node *next;
} Node;

// Function to create a new node with the spell name
Node* createNode(const char *spellName) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        printf("Oh no! Memory allocation failed for spell: %s\n", spellName);
        return NULL;
    }
    newNode->spellName = strdup(spellName);  // Allocate memory and copy the string
    newNode->next = NULL;
    return newNode;
}

// Function to insert a spell at the end of the linked list
void insertSpell(Node **head, const char *spellName) {
    Node *newNode = createNode(spellName);
    if (!newNode) {
        return;
    }
    if (*head == NULL) { // If the list is empty, make the new node the head
        *head = newNode;
    } else {
        Node *temp = *head;
        while (temp->next != NULL) { // Traverse to the end of the list
            temp = temp->next;
        }
        temp->next = newNode; // Link the new node
    }
    printf("The spell '%s' has been added to the grimoire.\n", spellName);
}

// Function to display all the spells in the linked list
void displaySpells(Node *head) {
    if (head == NULL) {
        printf("The grimoire is empty. No spells to display.\n");
        return;
    }
    printf("Spells in the grimoire:\n");
    Node *temp = head;
    while (temp != NULL) {
        printf("- %s\n", temp->spellName);
        temp = temp->next;
    }
}

// Function to delete a spell from the list
void deleteSpell(Node **head, const char *spellName) {
    if (*head == NULL) {
        printf("Cannot delete! The grimoire is empty.\n");
        return;
    }

    Node *temp = *head, *prev = NULL;

    // Check if the spell to delete is the head
    if (temp != NULL && strcmp(temp->spellName, spellName) == 0) {
        *head = temp->next; // Change head
        free(temp->spellName);
        free(temp);
        printf("The spell '%s' has been vanquished from the grimoire!\n", spellName);
        return;
    }

    // Search for the spell to be deleted
    while (temp != NULL && strcmp(temp->spellName, spellName) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // If the spell was not found
    if (temp == NULL) {
        printf("The spell '%s' was not found in the grimoire.\n", spellName);
        return;
    }

    // Unlink the spell from the linked list
    prev->next = temp->next;
    free(temp->spellName);
    free(temp);
    printf("The spell '%s' has been banished!\n", spellName);
}

// Function to free the linked list
void freeList(Node *head) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp->spellName);
        free(temp);
    }
    printf("The grimoire has been safely returned to the void.\n");
}

// Main function: A tale of spells
int main() {
    Node *grimoire = NULL;

    insertSpell(&grimoire, "Fireball");
    insertSpell(&grimoire, "Invisibility");
    insertSpell(&grimoire, "Thunder Strike");
    insertSpell(&grimoire, "Healing Light");

    displaySpells(grimoire);

    deleteSpell(&grimoire, "Invisibility");
    displaySpells(grimoire);

    deleteSpell(&grimoire, "Ice Storm"); // Trying to delete a non-existent spell

    freeList(grimoire);
    return 0;
}