//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a student record
struct Student {
    int id;
    char name[50];
    int age;
};

// Structure to represent a database
struct Database {
    int num_students;
    struct Student students[100];
};

// Function to add a student to the database
void add_student(struct Database *db, struct Student *student) {
    db->students[db->num_students++] = *student;
}

// Function to search for a student in the database
int search_student(struct Database *db, int id) {
    for (int i = 0; i < db->num_students; i++) {
        if (db->students[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Function to print all the students in the database
void print_students(struct Database *db) {
    for (int i = 0; i < db->num_students; i++) {
        printf("Student ID: %d\n", db->students[i].id);
        printf("Name: %s\n", db->students[i].name);
        printf("Age: %d\n", db->students[i].age);
    }
}

// Function to remove a student from the database
void remove_student(struct Database *db, int id) {
    int index = search_student(db, id);
    if (index != -1) {
        for (int i = index; i < db->num_students - 1; i++) {
            db->students[i] = db->students[i + 1];
        }
        db->num_students--;
    }
}

int main() {
    // Create a new database
    struct Database db;
    db.num_students = 0;

    // Add some students to the database
    struct Student student1 = {1, "Alice", 20};
    struct Student student2 = {2, "Bob", 25};
    struct Student student3 = {3, "Charlie", 30};
    add_student(&db, &student1);
    add_student(&db, &student2);
    add_student(&db, &student3);

    // Search for a student in the database
    int index = search_student(&db, 2);
    if (index != -1) {
        printf("Student found at index %d\n", index);
    } else {
        printf("Student not found\n");
    }

    // Print all the students in the database
    print_students(&db);

    // Remove a student from the database
    remove_student(&db, 2);

    // Print all the students in the database again
    print_students(&db);

    return 0;
}