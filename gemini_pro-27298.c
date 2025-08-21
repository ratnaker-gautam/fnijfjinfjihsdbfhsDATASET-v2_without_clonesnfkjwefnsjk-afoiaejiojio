//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of elements in the array.
#define MAX_SIZE 100

// Define the data structure for a student.
typedef struct {
  char name[50];
  int age;
  float gpa;
} Student;

// Define the comparison function for sorting students by name.
int compare_students_by_name(const void *a, const void *b) {
  const Student *student1 = (const Student *)a;
  const Student *student2 = (const Student *)b;

  return strcmp(student1->name, student2->name);
}

// Define the comparison function for sorting students by age.
int compare_students_by_age(const void *a, const void *b) {
  const Student *student1 = (const Student *)a;
  const Student *student2 = (const Student *)b;

  return student1->age - student2->age;
}

// Define the comparison function for sorting students by GPA.
int compare_students_by_gpa(const void *a, const void *b) {
  const Student *student1 = (const Student *)a;
  const Student *student2 = (const Student *)b;

  return student1->gpa - student2->gpa;
}

// Define the main function.
int main() {
  // Create an array of students.
  Student students[MAX_SIZE];

  // Initialize the array of students.
  for (int i = 0; i < MAX_SIZE; i++) {
    strcpy(students[i].name, "John Doe");
    students[i].age = 20;
    students[i].gpa = 3.0;
  }

  // Sort the array of students by name.
  qsort(students, MAX_SIZE, sizeof(Student), compare_students_by_name);

  // Print the array of students sorted by name.
  printf("Students sorted by name:\n");
  for (int i = 0; i < MAX_SIZE; i++) {
    printf("%s\n", students[i].name);
  }

  // Sort the array of students by age.
  qsort(students, MAX_SIZE, sizeof(Student), compare_students_by_age);

  // Print the array of students sorted by age.
  printf("\nStudents sorted by age:\n");
  for (int i = 0; i < MAX_SIZE; i++) {
    printf("%s\n", students[i].name);
  }

  // Sort the array of students by GPA.
  qsort(students, MAX_SIZE, sizeof(Student), compare_students_by_gpa);

  // Print the array of students sorted by GPA.
  printf("\nStudents sorted by GPA:\n");
  for (int i = 0; i < MAX_SIZE; i++) {
    printf("%s\n", students[i].name);
  }

  return 0;
}