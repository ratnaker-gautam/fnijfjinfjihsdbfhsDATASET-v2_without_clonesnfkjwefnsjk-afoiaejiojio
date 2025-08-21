//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define HASH_SIZE 53 // A prime number for better hash distribution

typedef struct Student {
    int id;
    char name[50];
    struct Student *next; // To handle collisions using chaining
} Student;

Student *hashTable[HASH_SIZE];

unsigned int hash(int id) {
    return id % HASH_SIZE;
}

void addStudent(int id, const char *name) {
    unsigned int index = hash(id);
    Student *newStudent = (Student *)malloc(sizeof(Student));
    newStudent->id = id;
    strcpy(newStudent->name, name);
    newStudent->next = NULL;

    if (hashTable[index] == NULL) {
        hashTable[index] = newStudent;
    } else {
        Student *current = hashTable[index];
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newStudent; // Add to the end of the list
    }
    printf("Student added: ID = %d, Name = %s\n", id, name);
}

Student *searchStudent(int id) {
    unsigned int index = hash(id);
    Student *current = hashTable[index];
    
    while (current != NULL) {
        if (current->id == id) {
            return current; // Student found
        }
        current = current->next;
    }
    return NULL; // Student not found
}

void displayStudents() {
    printf("All Students:\n");
    for (int i = 0; i < HASH_SIZE; i++) {
        Student *current = hashTable[i];
        while (current != NULL) {
            printf("ID = %d, Name = %s\n", current->id, current->name);
            current = current->next;
        }
    }
}

void freeMemory() {
    for (int i = 0; i < HASH_SIZE; i++) {
        Student *current = hashTable[i];
        while (current != NULL) {
            Student *toDelete = current;
            current = current->next;
            free(toDelete);
        }
        hashTable[i] = NULL; // Clear the pointer
    }
}

int main() {
    char name[50];
    int choice, id;

    // Initialize hash table
    for (int i = 0; i < HASH_SIZE; i++) {
        hashTable[i] = NULL;
    }

    while (1) {
        printf("\nStudent Database Indexing System\n");
        printf("1. Add Student\n");
        printf("2. Search Student\n");
        printf("3. Display All Students\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Student ID: ");
                scanf("%d", &id);
                printf("Enter Student Name: ");
                scanf("%s", name);
                addStudent(id, name);
                break;

            case 2:
                printf("Enter Student ID to search: ");
                scanf("%d", &id);
                Student *found = searchStudent(id);
                if (found) {
                    printf("Student Found: ID = %d, Name = %s\n", found->id, found->name);
                } else {
                    printf("Student with ID %d not found.\n", id);
                }
                break;

            case 3:
                displayStudents();
                break;

            case 4:
                freeMemory(); // Free allocated memory
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}