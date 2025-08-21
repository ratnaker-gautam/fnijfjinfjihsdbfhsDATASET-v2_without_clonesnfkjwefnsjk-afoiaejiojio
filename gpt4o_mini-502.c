//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *data;
    struct Node *next;
} Node;

// Function to create a new Node with a loving message
Node* createNode(char *message) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->data = (char*) malloc(strlen(message) + 1);
    strcpy(newNode->data, message);
    newNode->next = NULL;
    return newNode;
}

// Function to append a message to the end of the list
void append(Node **head, char *message) {
    Node *newNode = createNode(message);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node *temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Function to display all messages in the linked list
void displayMessages(Node *head) {
    Node *temp = head;
    printf("🌹 Our Collection of Romantic Messages 🌹\n");
    while (temp != NULL) {
        printf("💌 %s 💌\n", temp->data);
        temp = temp->next;
    }
    printf("💕✨ Let's continue creating our love story! ✨💕\n");
}

// Function to free all nodes in the linked list
void freeList(Node *head) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp->data);
        free(temp);
    }
}

// Function to insert a message at a given position
void insertAtPosition(Node **head, char *message, int position) {
    Node *newNode = createNode(message);
    if (position == 0) {
        newNode->next = *head;
        *head = newNode;
        return;
    }
    Node *temp = *head;
    for (int i = 0; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Position is out of bounds. Adding message at the end instead.\n");
        append(head, message);
        return;
    }
    newNode->next = temp->next;
    temp->next = newNode;
}

// Function to delete a message based on its position
void deleteAtPosition(Node **head, int position) {
    if (*head == NULL) {
        printf("Our love story is empty. Nothing to delete!\n");
        return;
    }
    
    Node *temp = *head;

    if (position == 0) {
        *head = temp->next;
        free(temp->data);
        free(temp);
        printf("💔 A message has been removed from our love list.\n");
        return;
    }

    for (int i = 0; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }

    if (temp == NULL || temp->next == NULL) {
        printf("Position is out of bounds. We cannot delete a non-existent message.\n");
        return;
    }

    Node *next = temp->next->next;
    free(temp->next->data);
    free(temp->next);
    temp->next = next;
    printf("💔 A message has been gracefully deleted from our love list.\n");
}

// Function to search for a message
void searchMessage(Node *head, char *message) {
    Node *temp = head;
    int position = 0;
    while (temp != NULL) {
        if (strcmp(temp->data, message) == 0) {
            printf("💖 Found your message: '%s' at position %d 💖\n", message, position);
            return;
        }
        temp = temp->next;
        position++;
    }
    printf("😢 Your message '%s' was not found in our collection.\n", message);
}

int main() {
    Node *loveList = NULL;

    append(&loveList, "You have my heart, forever and always.");
    append(&loveList, "Your smile brightens my darkest days.");
    append(&loveList, "In your eyes, I find my home.");
    displayMessages(loveList);

    insertAtPosition(&loveList, "Together, we are an unstoppable force.", 1);
    displayMessages(loveList);

    searchMessage(loveList, "Your smile brightens my darkest days.");
    
    deleteAtPosition(&loveList, 2);
    displayMessages(loveList);

    freeList(loveList);
    return 0;
}