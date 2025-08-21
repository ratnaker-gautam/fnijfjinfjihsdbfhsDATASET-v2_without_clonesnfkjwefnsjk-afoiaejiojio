//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for the happy faces using a linked list
typedef struct HappyFace {
    char name[30];
    struct HappyFace *next;
} HappyFace;

// Function prototypes
HappyFace* create_happy_face(const char* name);
void add_happy_face(HappyFace** head, const char* name);
void display_happy_faces(HappyFace* head);
void free_happy_faces(HappyFace* head);
void cheer_up(HappyFace* head);

int main() {
    HappyFace *happyList = NULL;

    // Add some happy faces
    add_happy_face(&happyList, "😊 Alice");
    add_happy_face(&happyList, "😃 Bob");
    add_happy_face(&happyList, "😁 Charlie");
    add_happy_face(&happyList, "😄 Dana");

    // Display the happy faces
    printf("Welcome to the Happy Faces list!\n");
    printf("Here's a cheerful lineup:\n");
    display_happy_faces(happyList);

    // Cheer up process
    printf("\nTime to cheer everyone up!\n");
    cheer_up(happyList);
    
    // Free allocated memory
    free_happy_faces(happyList);
    
    printf("\nThanks for visiting the Happy Faces list! 😊\n");
    return 0;
}

// Function to create a new happy face
HappyFace* create_happy_face(const char* name) {
    HappyFace* newFace = (HappyFace*)malloc(sizeof(HappyFace));
    if (newFace != NULL) {
        strncpy(newFace->name, name, sizeof(newFace->name));
        newFace->next = NULL;
    }
    return newFace;
}

// Function to add a happy face to the linked list
void add_happy_face(HappyFace** head, const char* name) {
    HappyFace* newFace = create_happy_face(name);
    if (newFace != NULL) {
        newFace->next = *head;
        *head = newFace;
    } else {
        printf("Failed to create a new happy face!\n");
    }
}

// Function to display the happy faces
void display_happy_faces(HappyFace* head) {
    HappyFace* current = head;
    while (current != NULL) {
        printf("  %s\n", current->name);
        current = current->next;
    }
}

// Cheer up all happy faces by adding more emoji
void cheer_up(HappyFace* head) {
    HappyFace* current = head;
    while (current != NULL) {
        strcat(current->name, " 🌟");
        current = current->next;
    }
    printf("All happy faces have been cheered up!\n");
    display_happy_faces(head);
}

// Function to free the allocated memory for happy faces
void free_happy_faces(HappyFace* head) {
    HappyFace* current = head;
    HappyFace* nextFace;
    while (current != NULL) {
        nextFace = current->next;
        free(current);
        current = nextFace;
    }
    printf("Freed up all happy faces resources. Bye! 👋\n");
}