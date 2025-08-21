//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define HASH_SIZE 31 // Simple prime number for hashing

typedef struct Student {
    int id;
    char name[50];
    char course[50];
    struct Student *next; // To handle collisions via chaining
} Student;

Student* hashTable[HASH_SIZE];

unsigned int hashFunction(int id) {
    return id % HASH_SIZE;
}

void initializeHashTable() {
    for(int i = 0; i < HASH_SIZE; i++) {
        hashTable[i] = NULL;
    }
}

void addStudent(int id, const char *name, const char *course) {
    Student *newStudent = (Student *)malloc(sizeof(Student));
    newStudent->id = id;
    strcpy(newStudent->name, name);
    strcpy(newStudent->course, course);
    newStudent->next = NULL;

    unsigned int index = hashFunction(id);

    if (hashTable[index] == NULL) {
        hashTable[index] = newStudent;
    } else {
        // Collision: add to the beginning of the chained list
        newStudent->next = hashTable[index];
        hashTable[index] = newStudent;
    }
    printf("Student with ID %d added successfully!\n", id);
}

Student* searchStudent(int id) {
    unsigned int index = hashFunction(id);
    Student *current = hashTable[index];

    while (current != NULL) {
        if (current->id == id) {
            return current; // Student found
        }
        current = current->next; // Move to next node in the chain
    }
    
    return NULL; // Student not found
}

void displayStudents() {
    printf("\nAll Students:\n");
    for (int i = 0; i < HASH_SIZE; i++) {
        Student *current = hashTable[i];
        while (current != NULL) {
            printf("ID: %d, Name: %s, Course: %s\n", current->id, current->name, current->course);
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
        hashTable[i] = NULL; // Set pointer to NULL after freeing
    }
}

int main() {
    initializeHashTable();
    int choice, id;
    char name[50], course[50];

    while (1) {
        printf("\nMenu:\n");
        printf("1. Add Student\n");
        printf("2. Search Student\n");
        printf("3. Display All Students\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter ID: ");
                scanf("%d", &id);
                printf("Enter Name: ");
                scanf("%s", name);
                printf("Enter Course: ");
                scanf("%s", course);
                addStudent(id, name, course);
                break;
            case 2:
                printf("Enter ID to search: ");
                scanf("%d", &id);
                Student *student = searchStudent(id);
                if (student != NULL) {
                    printf("Student found!\nID: %d, Name: %s, Course: %s\n", student->id, student->name, student->course);
                } else {
                    printf("Student with ID %d not found!\n", id);
                }
                break;
            case 3:
                displayStudents();
                break;
            case 4:
                freeMemory();
                printf("Exiting program. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}