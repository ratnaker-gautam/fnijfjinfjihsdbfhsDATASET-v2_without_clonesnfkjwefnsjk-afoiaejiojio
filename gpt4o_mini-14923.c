//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Structures for managing a list of students */
typedef struct Student {
    int id;
    char name[50];
    float gpa;
} Student;

typedef struct Node {
    Student student;
    struct Node *next;
} Node;

/* Function declarations */
Node* createNode(int id, const char *name, float gpa);
void addStudent(Node **head, int id, const char *name, float gpa);
void displayStudents(Node *head);
void freeList(Node *head);
void modifyGPA(Node *head, int id, float newGPA);
Node* findStudent(Node *head, int id);

/* Main function */
int main() {
    Node *studentsList = NULL;

    // Adding students to the list
    addStudent(&studentsList, 1, "Alice", 3.5);
    addStudent(&studentsList, 2, "Bob", 3.8);
    addStudent(&studentsList, 3, "Charlie", 3.2);
    
    // Displaying all students
    printf("Students List:\n");
    displayStudents(studentsList);
    
    // Modifying GPA for a student
    modifyGPA(studentsList, 2, 3.9);
    printf("\nAfter modifying Bob's GPA:\n");
    displayStudents(studentsList);
    
    // Find a student
    Node *foundStudent = findStudent(studentsList, 1);
    if (foundStudent) {
        printf("\nFound Student: %s with GPA: %.2f\n", foundStudent->student.name, foundStudent->student.gpa);
    } else {
        printf("Student not found!\n");
    }
    
    // Free allocated memory
    freeList(studentsList);
    return 0; // Program ends with success
}

// Function to create a new Node
Node* createNode(int id, const char *name, float gpa) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode) {
        newNode->student.id = id;
        strncpy(newNode->student.name, name, 49);
        newNode->student.name[49] = '\0'; // Ensure null termination
        newNode->student.gpa = gpa;
        newNode->next = NULL;
    }
    return newNode;
}

// Function to add a student to the list
void addStudent(Node **head, int id, const char *name, float gpa) {
    Node *newNode = createNode(id, name, gpa);
    if (newNode) {
        newNode->next = *head;
        *head = newNode;
    } else {
        printf("Memory allocation failed for new student!\n");
    }
}

// Function to display all students
void displayStudents(Node *head) {
    while (head != NULL) {
        printf("ID: %d, Name: %s, GPA: %.2f\n", head->student.id, head->student.name, head->student.gpa);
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

// Function to modify the GPA of a student
void modifyGPA(Node *head, int id, float newGPA) {
    while (head != NULL) {
        if (head->student.id == id) {
            head->student.gpa = newGPA;
            printf("GPA updated for ID %d\n", id);
            return;
        }
        head = head->next;
    }
    printf("Student with ID %d not found!\n", id);
}

// Function to find a student by ID
Node* findStudent(Node *head, int id) {
    while (head != NULL) {
        if (head->student.id == id) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}