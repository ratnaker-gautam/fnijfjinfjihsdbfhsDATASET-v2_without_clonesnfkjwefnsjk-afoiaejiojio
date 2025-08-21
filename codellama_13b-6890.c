//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: active
// Example Program: Unique C Database Indexing System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures for storing data
typedef struct {
  int id;
  char name[256];
  char address[256];
} Student;

typedef struct {
  int id;
  char subject[256];
  int grade;
} Marks;

// Function to print the contents of a student record
void printStudent(Student *student) {
  printf("ID: %d\n", student->id);
  printf("Name: %s\n", student->name);
  printf("Address: %s\n", student->address);
}

// Function to print the contents of a marks record
void printMarks(Marks *marks) {
  printf("ID: %d\n", marks->id);
  printf("Subject: %s\n", marks->subject);
  printf("Grade: %d\n", marks->grade);
}

// Function to perform a lookup on the student records
void lookupStudent(Student *student, int id) {
  // Iterate through the student records
  for (int i = 0; i < 10; i++) {
    // Check if the current record matches the given ID
    if (student[i].id == id) {
      // Print the contents of the record
      printStudent(&student[i]);
      return;
    }
  }

  // If no match was found, print an error message
  printf("No student with ID %d found.\n", id);
}

// Function to perform a lookup on the marks records
void lookupMarks(Marks *marks, int id) {
  // Iterate through the marks records
  for (int i = 0; i < 10; i++) {
    // Check if the current record matches the given ID
    if (marks[i].id == id) {
      // Print the contents of the record
      printMarks(&marks[i]);
      return;
    }
  }

  // If no match was found, print an error message
  printf("No marks with ID %d found.\n", id);
}

int main() {
  // Create an array of student records
  Student student[10];

  // Create an array of marks records
  Marks marks[10];

  // Populate the student records
  student[0].id = 1;
  strcpy(student[0].name, "John Doe");
  strcpy(student[0].address, "123 Main St");

  student[1].id = 2;
  strcpy(student[1].name, "Jane Doe");
  strcpy(student[1].address, "456 Elm St");

  // Populate the marks records
  marks[0].id = 1;
  strcpy(marks[0].subject, "Math");
  marks[0].grade = 90;

  marks[1].id = 2;
  strcpy(marks[1].subject, "Science");
  marks[1].grade = 85;

  // Perform a lookup on the student records
  lookupStudent(student, 1);

  // Perform a lookup on the marks records
  lookupMarks(marks, 1);

  return 0;
}