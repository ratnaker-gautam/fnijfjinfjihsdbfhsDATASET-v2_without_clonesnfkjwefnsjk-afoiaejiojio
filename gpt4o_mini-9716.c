//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for the linked list node
typedef struct Experiment {
    int id;                    // Unique identifier for the experiment
    char name[50];            // Name of the experiment
    char researcher[50];      // Name of the researcher
    struct Experiment* next;   // Pointer to the next node in the list
} Experiment;

// Function to create a new experiment node
Experiment* createExperiment(int id, const char* name, const char* researcher) {
    Experiment* newExperiment = (Experiment*)malloc(sizeof(Experiment));
    if (!newExperiment) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newExperiment->id = id;
    strcpy(newExperiment->name, name);
    strcpy(newExperiment->researcher, researcher);
    newExperiment->next = NULL;
    return newExperiment;
}

// Function to insert a new experiment at the end of the list
void insertExperiment(Experiment** head, int id, const char* name, const char* researcher) {
    Experiment* newExperiment = createExperiment(id, name, researcher);
    if (*head == NULL) {
        *head = newExperiment; // If the list is empty, set the new node as head
    } else {
        Experiment* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next; // Traverse to the end of the list
        }
        temp->next = newExperiment; // Link the new experiment at the end
    }
}

// Function to display all experiments in the list
void displayExperiments(Experiment* head) {
    Experiment* temp = head;
    printf("Experiments List:\n");
    while (temp != NULL) {
        printf("ID: %d, Name: %s, Researcher: %s\n", temp->id, temp->name, temp->researcher);
        temp = temp->next; // Move to the next node
    }
}

// Function to search for an experiment by ID
Experiment* searchExperiment(Experiment* head, int id) {
    Experiment* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            return temp; // Found the experiment
        }
        temp = temp->next; // Continue to the next node
    }
    return NULL; // Not found
}

// Function to delete an experiment from the list by ID
void deleteExperiment(Experiment** head, int id) {
    Experiment* temp = *head;
    Experiment* prev = NULL;

    // If the experiment to delete is the head
    if (temp != NULL && temp->id == id) {
        *head = temp->next; // Change head
        free(temp);         // Free the old head
        return;
    }

    // Search for the experiment to delete
    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    // If the experiment was not found
    if (temp == NULL) {
        printf("Experiment with ID %d not found.\n", id);
        return;
    }

    // Unlink the node from the list
    prev->next = temp->next; 
    free(temp); // Free memory
    printf("Experiment with ID %d deleted successfully.\n", id);
}

// Main function for testing the linked list operations
int main() {
    Experiment* head = NULL; // Initialize the head of the linked list

    // Insert experiments into the linked list
    insertExperiment(&head, 1, "Physics Experiment", "Dr. Einstein");
    insertExperiment(&head, 2, "Chemical Reaction", "Dr. Curie");
    insertExperiment(&head, 3, "Biology Culture Study", "Dr. Watson");

    // Display all experiments
    displayExperiments(head);

    // Search for an experiment
    int searchId = 2;
    Experiment* foundExperiment = searchExperiment(head, searchId);
    if (foundExperiment != NULL) {
        printf("Found Experiment - ID: %d, Name: %s, Researcher: %s\n", foundExperiment->id,
               foundExperiment->name, foundExperiment->researcher);
    } else {
        printf("Experiment with ID %d not found.\n", searchId);
    }

    // Delete an experiment
    deleteExperiment(&head, 1);
    displayExperiments(head); // Display after deletion

    // Clean up remaining experiments before exit
    while (head != NULL) {
        deleteExperiment(&head, head->id);
    }
    
    return 0;
}