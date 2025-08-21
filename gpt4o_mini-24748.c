//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for our Linked List
struct Node {
    char evidence[100];
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(char* evidenceData) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->evidence, evidenceData);
    newNode->next = NULL;
    return newNode;
}

// Function to insert a new evidence at the end of the list
void insertEvidence(struct Node** head, char* evidenceData) {
    struct Node* newNode = createNode(evidenceData);
    
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Function to display all evidence in the linked list
void displayEvidence(struct Node* head) {
    struct Node* current = head;
    if(current == NULL) {
        printf("No evidence recorded yet, Holmes!\n");
        return;
    }
    
    printf("List of Evidence:\n");
    while (current != NULL) {
        printf(" - %s\n", current->evidence);
        current = current->next;
    }
}

// Function to search for a specific piece of evidence
void searchEvidence(struct Node* head, char* searchItem) {
    struct Node* current = head;
    int index = 0;
    while (current != NULL) {
        if (strcmp(current->evidence, searchItem) == 0) {
            printf("Evidence '%s' found at position %d.\n", searchItem, index);
            return;
        }
        current = current->next;
        index++;
    }
    printf("Alas! The evidence '%s' could not be found.\n", searchItem);
}

// Function to delete a specific piece of evidence
void deleteEvidence(struct Node** head, char* evidenceData) {
    struct Node* temp = *head, *prev = NULL;

    // If the head node itself holds the evidence
    if (temp != NULL && strcmp(temp->evidence, evidenceData) == 0) {
        *head = temp->next;  // Changed head
        free(temp);          // Free old head
        printf("Evidence '%s' has been removed from the records.\n", evidenceData);
        return;
    }

    // Search for the evidence to be deleted
    while (temp != NULL && strcmp(temp->evidence, evidenceData) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // If evidence was not found
    if (temp == NULL) {
        printf("Could not find evidence '%s' to remove.\n", evidenceData);
        return;
    }

    // Unlink the node 
    prev->next = temp->next;
    free(temp);  // Free the memory for the deleted evidence
    printf("Evidence '%s' has been removed from the records.\n", evidenceData);
}

// Function to free the linked list
void freeList(struct Node* head) {
    struct Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Main function - the heart of the mystery investigation
int main() {
    struct Node* evidenceList = NULL;
    char command[100];
    char buffer[100];
  
    printf("Welcome to 221B Baker Street - A Sherlock Holmes investigation!\n");
  
    // Main Loop
    while (1) {
        printf("\nEnter a command (add/search/delete/display/exit): ");
        fgets(command, sizeof(command), stdin);
        strtok(command, "\n");  // Remove trailing newline
        
        if (strcmp(command, "add") == 0) {
            printf("Enter evidence to add: ");
            fgets(buffer, sizeof(buffer), stdin);
            strtok(buffer, "\n");  // Remove trailing newline
            insertEvidence(&evidenceList, buffer);
            printf("Evidence '%s' added to the list.\n", buffer);
        } else if (strcmp(command, "search") == 0) {
            printf("Enter evidence to search: ");
            fgets(buffer, sizeof(buffer), stdin);
            strtok(buffer, "\n");  // Remove trailing newline
            searchEvidence(evidenceList, buffer);
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter evidence to delete: ");
            fgets(buffer, sizeof(buffer), stdin);
            strtok(buffer, "\n");  // Remove trailing newline
            deleteEvidence(&evidenceList, buffer);
        } else if (strcmp(command, "display") == 0) {
            displayEvidence(evidenceList);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the investigation. Farewell!\n");
            break;
        } else {
            printf("Invalid command. Try again, Watson!\n");
        }
    }

    freeList(evidenceList);
    return 0;
}