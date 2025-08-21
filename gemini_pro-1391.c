//GEMINI-pro DATASET v1.0 Category: Educational ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256

// Declare a struct to represent a student
typedef struct
{
  char name[MAX_NAME_LENGTH];
  int age;
  double gpa;
} Student;

// Declare a function to print a student's information
void print_student(Student *student)
{
  printf("Name: %s\n", student->name);
  printf("Age: %d\n", student->age);
  printf("GPA: %.2f\n", student->gpa);
}

// Declare a function to compare two students by their GPAs
int compare_students(const void *student1, const void *student2)
{
  const Student *s1 = (const Student *)student1;
  const Student *s2 = (const Student *)student2;

  if (s1->gpa > s2->gpa)
  {
    return 1;
  }
  else if (s1->gpa < s2->gpa)
  {
    return -1;
  }
  else
  {
    return 0;
  }
}

int main()
{
  // Create an array of students
  Student students[] = {
    {"John Smith", 20, 3.5},
    {"Jane Doe", 21, 3.8},
    {"Michael Jones", 22, 3.2},
    {"Sarah Miller", 23, 3.9},
    {"Robert Brown", 24, 3.6},
  };

  // Print the original array of students
  printf("Original array of students:\n");
  for (int i = 0; i < 5; i++)
  {
    print_student(&students[i]);
    printf("\n");
  }

  // Sort the array of students by their GPAs
  qsort(students, 5, sizeof(Student), compare_students);

  // Print the sorted array of students
  printf("\nSorted array of students:\n");
  for (int i = 0; i < 5; i++)
  {
    print_student(&students[i]);
    printf("\n");
  }

  return 0;
}