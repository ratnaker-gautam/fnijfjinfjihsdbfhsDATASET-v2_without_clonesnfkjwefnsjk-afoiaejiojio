//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char clue[256];
    struct Node* next;
} Node;

Node* createNode(const char* clue) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->clue, clue, 256);
    newNode->next = NULL;
    return newNode;
}

void appendNode(Node** head, const char* clue) {
    Node* newNode = createNode(clue);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void displayClues(Node* head) {
    Node* temp = head;
    printf("Sherlock's Clues:\n");
    while (temp != NULL) {
        printf("- %s\n", temp->clue);
        temp = temp->next;
    }
}

Node* searchClue(Node* head, const char* clue) {
    Node* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->clue, clue) == 0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void deleteClue(Node** head, const char* clue) {
    Node* temp = *head;
    Node* prev = NULL;

    while (temp != NULL && strcmp(temp->clue, clue) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Clue '%s' not found!\n", clue);
        return;
    }

    if (prev == NULL) {
        *head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    printf("Clue '%s' has been removed from the list.\n", clue);
}

void freeList(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    Node* clueList = NULL;

    printf("Ah, a new case! Let us compile the clues.\n");

    appendNode(&clueList, "The scent of tobacco lingered in the air.");
    appendNode(&clueList, "A bloody dagger was found near the pantry.");
    appendNode(&clueList, "Footprints lead towards the empty manor.");
    appendNode(&clueList, "A mysterious letter was slipped under the door.");

    displayClues(clueList);

    const char* clueToSearch = "A bloody dagger was found near the pantry.";
    if (searchClue(clueList, clueToSearch)) {
        printf("The clue '%s' has been found!\n", clueToSearch);
    } else {
        printf("The clue '%s' remains a mystery.\n", clueToSearch);
    }

    deleteClue(&clueList, "Footprints lead towards the empty manor.");
    displayClues(clueList);

    deleteClue(&clueList, "An unknown clue.");
    
    freeList(clueList);
    printf("All clues have been filed away, my dear Watson.\n");

    return 0;
}